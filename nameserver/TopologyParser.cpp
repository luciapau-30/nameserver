#include "TopologyParser.h"

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>

namespace {

TopologyNode::Type parseNodeType(const std::string& rawType) {
    if (rawType == "CLIENT") {
        return TopologyNode::Type::CLIENT;
    }
    if (rawType == "SWITCH") {
        return TopologyNode::Type::SWITCH;
    }
    if (rawType == "SERVER") {
        return TopologyNode::Type::SERVER;
    }
    throw std::runtime_error("Unknown topology node type");
}

int parseCountLine(const std::string& line, const std::string& expectedPrefix) {
    if (!line.starts_with(expectedPrefix)) {
        throw std::runtime_error("Malformed topology count line");
    }

    const std::string countText = line.substr(expectedPrefix.size());
    size_t consumed = 0;
    const int count = std::stoi(countText, &consumed);
    if (consumed != countText.size() || count < 0) {
        throw std::runtime_error("Invalid topology count");
    }
    return count;
}

}

NetworkTopology TopologyParser::parseFromFile(const std::string& topologyFilePath) {
    std::ifstream input(topologyFilePath);
    if (!input.is_open()) {
        throw std::runtime_error("Unable to open topology file");
    }

    NetworkTopology topology;
    std::string line;

    if (!std::getline(input, line)) {
        throw std::runtime_error("Missing NUM_NODES line");
    }
    const int numNodes = parseCountLine(line, "NUM_NODES: ");

    for (int index = 0; index < numNodes; ++index) {
        if (!std::getline(input, line)) {
            throw std::runtime_error("Missing topology node line");
        }
        std::istringstream lineStream(line);
        int id = -1;
        std::string rawType;
        std::string rawIpAddress;
        if (!(lineStream >> id >> rawType >> rawIpAddress)) {
            throw std::runtime_error("Malformed topology node line");
        }

        TopologyNode node{
            .id = id,
            .type = parseNodeType(rawType),
            .ipAddress = rawIpAddress == "NO_IP" ? std::nullopt : std::optional<std::string>(rawIpAddress)
        };
        topology.addNode(node);
    }

    if (!std::getline(input, line)) {
        throw std::runtime_error("Missing NUM_LINKS line");
    }
    const int numLinks = parseCountLine(line, "NUM_LINKS: ");

    for (int index = 0; index < numLinks; ++index) {
        if (!std::getline(input, line)) {
            throw std::runtime_error("Missing topology link line");
        }
        std::istringstream lineStream(line);
        int originId = -1;
        int destinationId = -1;
        int cost = -1;
        if (!(lineStream >> originId >> destinationId >> cost)) {
            throw std::runtime_error("Malformed topology link line");
        }
        topology.addUndirectedEdge(originId, destinationId, cost);
    }

    return topology;
}

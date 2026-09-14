#include "NetworkTopology.h"

#include <stdexcept>

void NetworkTopology::addNode(const TopologyNode& node) {
    if (nodeIndexById.contains(node.id)) {
        throw std::runtime_error("Duplicate topology node id");
    }

    nodeIndexById[node.id] = nodes.size();
    nodes.push_back(node);
    adjacencyList[node.id] = {};

    if (node.ipAddress.has_value()) {
        nodeIdByIpAddress[*node.ipAddress] = node.id;
    }
    if (node.type == TopologyNode::Type::SERVER) {
        serverNodeIds.push_back(node.id);
    }
}

void NetworkTopology::addUndirectedEdge(int originId, int destinationId, int cost) {
    if (!nodeIndexById.contains(originId) || !nodeIndexById.contains(destinationId)) {
        throw std::runtime_error("Topology link references an unknown node");
    }
    adjacencyList[originId].push_back({destinationId, cost});
    adjacencyList[destinationId].push_back({originId, cost});
}

const std::vector<TopologyNode>& NetworkTopology::getNodes() const {
    return nodes;
}

const std::vector<std::pair<int, int>>& NetworkTopology::getNeighbors(int nodeId) const {
    return adjacencyList.at(nodeId);
}

std::optional<int> NetworkTopology::findNodeIdByIpAddress(const std::string& ipAddress) const {
    const auto iterator = nodeIdByIpAddress.find(ipAddress);
    if (iterator == nodeIdByIpAddress.end()) {
        return std::nullopt;
    }
    return iterator->second;
}

const std::vector<int>& NetworkTopology::getServerNodeIds() const {
    return serverNodeIds;
}

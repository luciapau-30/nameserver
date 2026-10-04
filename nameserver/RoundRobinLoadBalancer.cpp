#include "RoundRobinLoadBalancer.h"

#include <fstream>
#include <stdexcept>
#include <string>

RoundRobinLoadBalancer::RoundRobinLoadBalancer(const std::string& ipListFilePath) : nextIndex(0) {
    std::ifstream input(ipListFilePath);
    if (!input.is_open()) {
        throw std::runtime_error("Unable to open round-robin IP list file");
    }

    std::string line;
    while (std::getline(input, line)) {
        if (!line.empty()) {
            serverIps.push_back(line);
        }
    }

    if (serverIps.empty()) {
        throw std::runtime_error("Round-robin IP list file is empty");
    }
}

std::optional<std::string> RoundRobinLoadBalancer::selectServerIpForClient(const std::string&) {
    // TODO: Return the next IP address in serverIps and update nextIndex so
    // that repeated successful queries cycle through the list in round-robin
    // order. Do not advance the state for invalid DNS queries; that logic
    // belongs in the DNS request handler. 

    size_t nextIndex_temp = nextIndex;

    nextIndex++; 
    if (nextIndex >= serverIps.size()) {
        nextIndex = 0; 
    }

    return serverIps[nextIndex_temp];

    // throw std::runtime_error("TODO: implement round-robin selection");
}

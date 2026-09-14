#include "GeolocationLoadBalancer.h"

#include "TopologyParser.h"

#include <stdexcept>

GeolocationLoadBalancer::GeolocationLoadBalancer(const std::string& topologyFilePath)
    : topology(TopologyParser::parseFromFile(topologyFilePath)) {
}

std::optional<std::string> GeolocationLoadBalancer::selectServerIpForClient(const std::string&) {
    // TODO: Given a client IP address:
    // 1. Find the corresponding CLIENT node in the topology.
    // 2. Compute shortest-path distances from that client to all reachable nodes.
    // 3. Choose the closest SERVER node.
    // 4. Return the selected server's IP address.
    // If the client is unknown or no server is reachable, return std::nullopt.
    throw std::runtime_error("TODO: implement geolocation selection");
}

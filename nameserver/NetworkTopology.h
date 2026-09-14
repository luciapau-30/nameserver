#ifndef NAMESERVER_NETWORKTOPOLOGY_H
#define NAMESERVER_NETWORKTOPOLOGY_H

#include <optional>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

struct TopologyNode {
    enum class Type {
        CLIENT,
        SWITCH,
        SERVER
    };

    int id;
    Type type;
    std::optional<std::string> ipAddress;
};

class NetworkTopology {
public:
    void addNode(const TopologyNode& node);
    void addUndirectedEdge(int originId, int destinationId, int cost);

    const std::vector<TopologyNode>& getNodes() const;
    const std::vector<std::pair<int, int>>& getNeighbors(int nodeId) const;
    std::optional<int> findNodeIdByIpAddress(const std::string& ipAddress) const;
    const std::vector<int>& getServerNodeIds() const;

private:
    std::vector<TopologyNode> nodes;
    std::unordered_map<int, size_t> nodeIndexById;
    std::unordered_map<int, std::vector<std::pair<int, int>>> adjacencyList;
    std::unordered_map<std::string, int> nodeIdByIpAddress;
    std::vector<int> serverNodeIds;
};

#endif

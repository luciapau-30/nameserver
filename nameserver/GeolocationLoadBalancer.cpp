#include "GeolocationLoadBalancer.h"

#include "TopologyParser.h"

#include <stdexcept>
#include <unordered_map>
#include <vector> // for using vector in dikstra's 
#include <limits> // for using infinity vals in my dikstra's algorithm 
#include <queue> // for pq 
#include <utility> // for std::pair

GeolocationLoadBalancer::GeolocationLoadBalancer(const std::string& topologyFilePath)
    : topology(TopologyParser::parseFromFile(topologyFilePath)) {
}

// class GeolocationLoadBalancer : public ILoadBalancer {
//     public:
//         explicit GeolocationLoadBalancer(const std::string& topologyFilePath);
//         std::optional<std::string> selectServerIpForClient(const std::string& clientIp) override;
    
//     private:
//         NetworkTopology topology;
//     };
//     std::optional<std::string> selectServerIpForClient(const std::string& clientIp) override;
    std::optional<std::string> GeolocationLoadBalancer::selectServerIpForClient(const std::string& clientIp) {
    return dikstra(clientIp);
    // TODO: Given a client IP address:
    // 1. Find the corresponding CLIENT node in the topology.
    // std::optional<int> findNodeIdByIpAddress(const std::string& ipAddress) const; 

    // find client node in topology, this is my starting node 

    // 2. Compute shortest-path distances from that client to all reachable nodes.


    // 3. Choose the closest SERVER node.
    // 4. Return the selected server's IP address.
    // If the client is unknown or no server is reachable, return std::nullopt.
    // throw std::runtime_error("TODO: implement geolocation selection");
}


// //nodeIndexById[node.id] = nodes.size();
// nodes.push_back(node);
// adjacencyList[node.id] = {};


// nodeIndexById[node.id] = nodes.size();
// nodes.push_back(node);
// adjacencyList[node.id] = {};

// const std::vector<std::pair<int, int>>& getNeighbors(int nodeId) const;


/// https://www.geeksforgeeks.org/dsa/dijkstras-shortest-path-algorithm-greedy-algo-7/

    std::optional<std::string> GeolocationLoadBalancer::dikstra(const std::string& clientIp) // find client node in topology

    {

            // find client node in topology, this is my starting node 
        std::optional<int> clientNodeId = topology.findNodeIdByIpAddress(clientIp);


        

        // std::optional<int> clientNodeId = topology.findNodeIdByIpAddress(clientIp); 
        // gives back client's IP address as its node ID. 
        // check for errors here 

        if (clientNodeId == std::nullopt) {
            return std::nullopt; // client is unknown, coulndt find it in our topology 
        }

        //     const std::vector<std::pair<int, int>>& getNeighbors(int nodeId) const;
        /// get neighbors 

        // std::vector<std::pair<int, int>> curr_neighbors = topology.getNeighbors(clientNodeId.value());


        // int n = curr_neighbors.size();

       ///  std::priority_queue<ElementType, ContainerType, ComparisonRule> name;
        std::priority_queue<std::pair<int, int>, std::vector<std::pair<int, int>>,
        std::greater<std::pair<int, int>>> pq;

        /// for distances 
        std::unordered_map<int, int> dist;
        dist[clientNodeId.value()] = 0;


        // initialize all distances to infinity, except source node which is going o be 0
        for (auto &node : topology.getNodes()) {
            if (node.id != clientNodeId.value()) {
                dist[node.id] = std::numeric_limits<int>::max();
            }
        }

        /// {0, inf, inf, inf, inf....} ////

        dist[clientNodeId.value()] = 0; //// dist to myself is 0 

        pq.push(std::make_pair(0, clientNodeId.value())); // start with just myself 

        while (pq.empty() == false){

            int curr_node = pq.top().second;
            int curr_dist = pq.top().first;

            pq.pop(); // just removed the first node 

            if (curr_dist > dist[curr_node]) {
                continue; // alr fonund a shorter path to this node before
            }

            for (auto &neighbors : topology.getNeighbors(curr_node)){
                int curr_neighbor_id = neighbors.first;
                int curr_edge_cost = neighbors.second;


                if (dist[curr_neighbor_id] > dist[curr_node] + curr_edge_cost) {

                    dist[curr_neighbor_id] = dist[curr_node] + curr_edge_cost;
                    pq.push(std::make_pair(dist[curr_neighbor_id], curr_neighbor_id));
            }

        }

    }

    ////     const std::vector<int>& getServerNodeIds() const;
    /// close shortest server node 
    int n = pq.size(); 
    std::optional<int> server_closest_id = std::nullopt;
    int min_dist = std::numeric_limits<int>::max();

    // pq now has an adj lsit with closest distances. but these are all types of nodes
    // so i want to loop only through server ones
    /// when i get out, i have foudn the closest server to my source 


    // make sure it's full 
    // if (server_closest_id != std::nullopt) {

    //     // get the ip address from this server 
    //     for (auto &node : topology.getNodes()) {
    //         if (node.id == server_closest_id.value()) {
    //             return node.ipAddress; // returning the closes ip address acc to whaty i found 
    //         }
    //     }
        
    // }
    // else {
    //     return std::nullopt; // no server reachable in here 
    // }



    ////     const std::vector<int>& getServerNodeIds() const;
    /// close shortest server node 


    // pq now has an adj lsit with closest distances. but these are all types of nodes
    // so i want to loop only through server ones
    /// when i get out, i have foudn the closest server to my source 

    for (int server_ids: topology.getServerNodeIds()){

        int curr_dist = dist[server_ids];
        if (curr_dist == std::numeric_limits<int>::max()) {
            continue; 
        }

        if (curr_dist < min_dist) {
            min_dist = curr_dist;
            server_closest_id = server_ids;
        }
        if (curr_dist == min_dist){

            /// choose the one w the smaller server Id
            if (server_ids < server_closest_id.value()) {
                server_closest_id = server_ids;
            
        }
    }

}


    // make sure it's full 
    if (server_closest_id != std::nullopt) {

        // get the ip address from this server 
        for (auto &node : topology.getNodes()) {
            if (node.id == server_closest_id.value()) {
                return node.ipAddress; // returning the closes ip address acc to whaty i found 
            }
        }
        
    }
    return std::nullopt; 


    


    /// returnt hat server's ip address

    }








#ifndef NAMESERVER_GEOLOCATIONLOADBALANCER_H
#define NAMESERVER_GEOLOCATIONLOADBALANCER_H

#include "ILoadBalancer.h"
#include "NetworkTopology.h"

#include <string>

class GeolocationLoadBalancer : public ILoadBalancer {
public:
    explicit GeolocationLoadBalancer(const std::string& topologyFilePath);
    std::optional<std::string> selectServerIpForClient(const std::string& clientIp) override;

    /// adding dikstra's algorithm to find the hsortest path from source to all reachable nodes 


private:
    NetworkTopology topology;
    std::optional<std::string> dikstra(const std::string& clientIp); // find client node in topology

};

#endif

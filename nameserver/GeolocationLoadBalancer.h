#ifndef NAMESERVER_GEOLOCATIONLOADBALANCER_H
#define NAMESERVER_GEOLOCATIONLOADBALANCER_H

#include "ILoadBalancer.h"
#include "NetworkTopology.h"

#include <string>

class GeolocationLoadBalancer : public ILoadBalancer {
public:
    explicit GeolocationLoadBalancer(const std::string& topologyFilePath);
    std::optional<std::string> selectServerIpForClient(const std::string& clientIp) override;

private:
    NetworkTopology topology;
};

#endif

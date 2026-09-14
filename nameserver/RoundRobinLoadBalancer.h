#ifndef NAMESERVER_ROUNDROBINLOADBALANCER_H
#define NAMESERVER_ROUNDROBINLOADBALANCER_H

#include "ILoadBalancer.h"

#include <cstddef>
#include <string>
#include <vector>

class RoundRobinLoadBalancer : public ILoadBalancer {
public:
    explicit RoundRobinLoadBalancer(const std::string& ipListFilePath);
    std::optional<std::string> selectServerIpForClient(const std::string& clientIp) override;

private:
    std::vector<std::string> serverIps;
    size_t nextIndex;
};

#endif

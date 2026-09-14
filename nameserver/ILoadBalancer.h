#ifndef NAMESERVER_ILOADBALANCER_H
#define NAMESERVER_ILOADBALANCER_H

#include <optional>
#include <string>

class ILoadBalancer {
public:
    virtual ~ILoadBalancer() = default;
    virtual std::optional<std::string> selectServerIpForClient(const std::string& clientIp) = 0;
};

#endif

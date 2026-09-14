#ifndef NAMESERVER_NAMESERVERCONFIG_H
#define NAMESERVER_NAMESERVERCONFIG_H

#include <cstdint>
#include <optional>
#include <string>

struct NameServerConfig {
    std::string bindIp;
    uint16_t bindPort;
    std::string domainName;
    std::string logFileName;
    std::optional<std::string> roundRobinIpListFilePath;
    std::optional<std::string> networkTopologyFilePath;

    static NameServerConfig parseFromCommandLine(int argc, char* argv[]);
};

#endif

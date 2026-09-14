#include "NameServerConfig.h"

#include <stdexcept>
#include <string>
#include <unordered_map>

namespace {

uint16_t parsePort(const std::string& value) {
    size_t consumed = 0;
    const unsigned long port = std::stoul(value, &consumed);
    if (consumed != value.size() || port > 65535) {
        throw std::runtime_error("Invalid port");
    }
    return static_cast<uint16_t>(port);
}

}

NameServerConfig NameServerConfig::parseFromCommandLine(int argc, char* argv[]) {
    std::unordered_map<std::string, std::string> options;
    for (int index = 1; index < argc; index += 2) {
        if (index + 1 >= argc) {
            throw std::runtime_error("Missing value for command line option");
        }
        options[argv[index]] = argv[index + 1];
    }

    const auto requireOption = [&](const std::string& key) -> std::string {
        const auto iterator = options.find(key);
        if (iterator == options.end()) {
            throw std::runtime_error("Missing required option: " + key);
        }
        return iterator->second;
    };

    NameServerConfig config{
        .bindIp = requireOption("--ip"),
        .bindPort = parsePort(requireOption("--port")),
        .domainName = requireOption("--domain"),
        .logFileName = requireOption("--log-file-name"),
        .roundRobinIpListFilePath = std::nullopt,
        .networkTopologyFilePath = std::nullopt
    };

    if (const auto iterator = options.find("--round-robin-ip-list-file-path"); iterator != options.end()) {
        config.roundRobinIpListFilePath = iterator->second;
    }
    if (const auto iterator = options.find("--network-topology-file-path"); iterator != options.end()) {
        config.networkTopologyFilePath = iterator->second;
    }

    if (config.roundRobinIpListFilePath.has_value() == config.networkTopologyFilePath.has_value()) {
        throw std::runtime_error("Exactly one load balancer mode must be specified");
    }

    return config;
}

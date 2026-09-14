#ifndef NAMESERVER_TOPOLOGYPARSER_H
#define NAMESERVER_TOPOLOGYPARSER_H

#include "NetworkTopology.h"

#include <string>

class TopologyParser {
public:
    static NetworkTopology parseFromFile(const std::string& topologyFilePath);
};

#endif

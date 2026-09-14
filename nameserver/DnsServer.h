#ifndef NAMESERVER_DNSSERVER_H
#define NAMESERVER_DNSSERVER_H

#include "DnsQueryHandler.h"
#include "NameServerConfig.h"

class DnsServer {
public:
    DnsServer(const NameServerConfig& config, DnsQueryHandler& queryHandler);
    ~DnsServer();
    void run();

private:
    int socketFileDescriptor;
    DnsQueryHandler& queryHandler;
};

#endif

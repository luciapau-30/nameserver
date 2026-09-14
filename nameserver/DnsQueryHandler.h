#ifndef NAMESERVER_DNSQUERYHANDLER_H
#define NAMESERVER_DNSQUERYHANDLER_H

#include "ILoadBalancer.h"
#include "NameServerLogger.h"

#include <string>

#include "DNS/DNSMessage.h"

class DnsQueryHandler {
public:
    DnsQueryHandler(std::string authoritativeDomainName, ILoadBalancer& loadBalancer, NameServerLogger& logger);
    DNSMessage buildResponse(const DNSMessage& queryMessage, const std::string& clientIp);

private:
    std::string authoritativeDomainName;
    ILoadBalancer& loadBalancer;
    NameServerLogger& logger;

    static std::string normalizeDomainName(const std::string& domainName);
    DNSMessage buildBaseResponse(const DNSMessage& queryMessage, DNSRcode responseCode) const;
    DNSResourceRecord buildARecordAnswer(const DNSDomainName& name, const std::string& serverIp) const;
};

#endif

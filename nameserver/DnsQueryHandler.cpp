#include "DnsQueryHandler.h"

#include <algorithm>
#include <cctype>
#include <string>

DnsQueryHandler::DnsQueryHandler(std::string authoritativeDomainName, ILoadBalancer& loadBalancer, NameServerLogger& logger)
    : authoritativeDomainName(normalizeDomainName(authoritativeDomainName)),
      loadBalancer(loadBalancer),
      logger(logger) {
}

DNSMessage DnsQueryHandler::buildResponse(const DNSMessage& queryMessage, const std::string&) {
    // TODO: Implement the DNS protocol logic for this assignment.
    // Suggested approach:
    // 1. Validate that the message contains exactly one question.
    // 2. Check whether the queried name matches authoritativeDomainName.
    //    If not, return a NAME_ERROR response.
    // 3. Check whether the query is for an A record in class IN.
    //    Unsupported types should return NO_ERROR with zero answers.
    // 4. Ask the load balancer to choose a server IP for this client.
    // 5. If a server IP exists, create one A-record answer and update ANCOUNT.
    // 6. Log the successful resolution.
    (void) queryMessage;
    throw std::runtime_error("TODO: implement DNS query handling");
}

std::string DnsQueryHandler::normalizeDomainName(const std::string& domainName) {
    std::string normalized = domainName;
    std::transform(normalized.begin(), normalized.end(), normalized.begin(), [](unsigned char character) {
        return static_cast<char>(std::tolower(character));
    });
    if (!normalized.empty() && !normalized.ends_with('.')) {
        normalized.push_back('.');
    }
    return normalized;
}

DNSMessage DnsQueryHandler::buildBaseResponse(const DNSMessage& queryMessage, DNSRcode responseCode) const {
    // TODO: Build a response message that copies the query ID/question and sets
    // the correct DNS header flags for an authoritative answer.
    (void) queryMessage;
    (void) responseCode;
    throw std::runtime_error("TODO: build a DNS response header");
}

DNSResourceRecord DnsQueryHandler::buildARecordAnswer(const DNSDomainName& name, const std::string& serverIp) const {
    // TODO: Construct a DNSResourceRecord for an IPv4 A record that points to
    // serverIp. You will need to fill in NAME, TYPE, CLASS, TTL, RDLENGTH, and
    // RDATA.
    (void) name;
    (void) serverIp;
    throw std::runtime_error("TODO: build an A-record answer");
}

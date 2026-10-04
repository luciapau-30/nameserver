#include "DnsQueryHandler.h"

#include <algorithm>
#include <cctype>
#include <string>

DnsQueryHandler::DnsQueryHandler(std::string authoritativeDomainName, ILoadBalancer& loadBalancer, NameServerLogger& logger)
    : authoritativeDomainName(normalizeDomainName(authoritativeDomainName)),
      loadBalancer(loadBalancer),
      logger(logger) {
}

DNSMessage DnsQueryHandler::buildResponse(const DNSMessage& queryMessage, const std::string&clientIp) {
    // Suggested approach:
    // extract q name 
    std::string queryName = queryMessage.question.QNAME.toString(); 

    // normalize case insenstiive and fully qualified 
    //     static std::string normalizeDomainName(const std::string& domainName)
    queryName = normalizeDomainName(queryName); 

     // 1. Validate that the message contains exactly one question.

// /    header.QDCOUNT = buffer.deserializeUInt16();
    if (queryMessage.header.QDCOUNT != 1) {
        return buildBaseResponse(queryMessage, DNSRcode::FORMAT_ERROR);
    }

    // 2. Check whether the queried name matches authoritativeDomainName.
    //    If not, return a NAME_ERROR response.

    if (queryName != authoritativeDomainName){
        return buildBaseResponse(queryMessage, DNSRcode::NAME_ERROR);
    }
    // 3. Check whether the query is for an A record in class IN.
    //    Unsupported types should return NO_ERROR with zero answers.

    if (queryMessage.question.QTYPE != DNSQType::A || queryMessage.question.QCLASS != DNSQClass::IN) {
        return buildBaseResponse(queryMessage, DNSRcode::NO_ERROR);
    }

    // 4. Ask the load balancer to choose a server IP for this client.

    std::optional<std::string> serverIp = loadBalancer.selectServerIpForClient(clientIp);  /// will onyl work with optional 
    if (serverIp == std::nullopt){
        return buildBaseResponse(queryMessage, DNSRcode::NO_ERROR);
    }

    // 5. If a server IP exists, create one A-record answer and update ANCOUNT.
    // queryMessage.answers.push_back(buildARecordAnswer(queryMessage.question.QNAME, serverIp.value()));


    // 6. Log the successful resolution.
   
    // (void) queryMessage;
    // throw std::runtime_error("TODO: implement DNS query handling");

    DNSMessage response{};

    response = buildBaseResponse(queryMessage, DNSRcode::NO_ERROR);
    response.answers.push_back(buildARecordAnswer(queryMessage.question.QNAME, serverIp.value()));
    

    std::string log_name = queryMessage.question.QNAME.toString();
    log_name = log_name.substr(0, log_name.size() - 1); // this removes dot for logging 

    logger.logResolution(clientIp, log_name, serverIp.value());

    response.header.ANCOUNT = 1;
    return response; 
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
    // (void) queryMessage;
    // (void) responseCode;
    // throw std::runtime_error("TODO: build a DNS response header");

    DNSMessage response{}; 

    // steps from readme 

    // copies the query id 
    response.header.ID = queryMessage.header.ID;

    // copies original question
    response.question = queryMessage.question; 

    // qr == 1
    response.header.QR = 1;

    // aa=1
    response.header.AA = 1; 

    response.header.RD = queryMessage.header.RD;

    // RA = 0
    response.header.RA =0; 

    // sets qrcode 
    response.header.RCODE = responseCode;

    // init answer counts correctly 
    response.header.ANCOUNT = 0;
    response.header.QDCOUNT = 1;
    response.header.NSCOUNT = 0;
    response.header.ARCOUNT = 0;

    // giving errors if i ddin't init all



    return response; 

}

DNSResourceRecord DnsQueryHandler::buildARecordAnswer(const DNSDomainName& name, const std::string& serverIp) const {
    // TODO: Construct a DNSResourceRecord for an IPv4 A record that points to
    // serverIp. You will need to fill in NAME, TYPE, CLASS, TTL, RDLENGTH, and
    // RDATA.
    /// update AN-COUNT

    DNSResourceRecord answer; 

    // name == domain name 
    answer.NAME = name;

    // type = 1 for A
    answer.TYPE = DNSRRType::A;  // a 

    answer.CLASS = DNSRRClass::IN; // in

    answer.TTL = 0; 

    answer.RDLENGTH = 4; // ipv4 address is 4 bytes

    answer.RDATA = DNSResourceRecord::RecordDataTypes::A(serverIp);
    // record.RDATA = DNSResourceRecord::RecordDataTypes::A::deserialize(buffer);

    // answer.ANCOUNT = answer.ANCOUNT + 1;

    return answer; 

    // (void) name;
    // (void) serverIp;
    // throw std::runtime_error("TODO: build an A-record answer");
}

#include "DnsServer.h"

#include <cerrno>
#include <stdexcept>
#include <system_error>

#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
#include <span>
#include <vector>
#include <cstddef> 

DnsServer::DnsServer(const NameServerConfig& config, DnsQueryHandler& queryHandler)
    : socketFileDescriptor(-1),
      queryHandler(queryHandler) {
    socketFileDescriptor = socket(AF_INET, SOCK_DGRAM, 0);
    if (socketFileDescriptor < 0) {
        throw std::system_error(errno, std::generic_category(), "socket");
    }

    sockaddr_in serverAddress{};
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(config.bindPort);
    if (inet_pton(AF_INET, config.bindIp.c_str(), &serverAddress.sin_addr) != 1) {
        throw std::runtime_error("Invalid bind IP address");
    }

    const int reuseAddress = 1;
    setsockopt(socketFileDescriptor, SOL_SOCKET, SO_REUSEADDR, &reuseAddress, sizeof(reuseAddress));

    if (bind(socketFileDescriptor, reinterpret_cast<sockaddr*>(&serverAddress), sizeof(serverAddress)) < 0) {
        throw std::system_error(errno, std::generic_category(), "bind");
    }
}

DnsServer::~DnsServer() {
    if (socketFileDescriptor >= 0) {
        close(socketFileDescriptor);
    }
}

void DnsServer::run() {
    // TODO: Implement the UDP receive/parse/respond loop.
    // A typical iteration should:
    // 1. recvfrom() a DNS query packet.

    // from readme
    // allocate fixed size buffer 
    std::byte buffer[1024]; 
    // TODO: Implement the UDP receive/parse/respond loop.
    // A typical iteration should:
    // 1. recvfrom() a DNS query packet.

    // from readme
    while (true) {
        sockaddr_in client_addr{};
        socklen_t client_addr_len = sizeof(client_addr);
        // call recvfrom to receive next datagram 
        ssize_t msgLen  = recvfrom(
            socketFileDescriptor, buffer, sizeof(buffer), 0,
           (sockaddr*)&client_addr, &client_addr_len);

        if (msgLen < 0) {
            throw std::system_error(errno, std::generic_category(), "recvfrom"); // following error format above from code given
        }
        // 2. Deserialize the packet into a DNSMessage.

        std::span<const std::byte> data(buffer, msgLen); ///
        DNSMessage queryMessg;  
        //  signature from dnsmessage. have to match argument
        // DNSMessage DNSMessage::deserialize(std::span<const std::byte> data)

        try {
            queryMessg = DNSMessage::deserialize(data); 
        }
        catch (const std::exception&) {
            continue;
        }
        // 3. Convert the client socket address into a dotted-decimal IP string.
        /// 3.4 IP Addresses, Part Deux, https://beej.us/guide/bgnet/html/ beejs guide 

        char ip4[INET_ADDRSTRLEN];  // space to hold the IPv4 string
        if (inet_ntop(AF_INET, &(client_addr.sin_addr), ip4, INET_ADDRSTRLEN) == nullptr) {
            continue; 
        }
        
        // 4. Ask DnsQueryHandler to build a response.
        // DNSMessage DnsQueryHandler::buildResponse(const DNSMessage& queryMessage, const std::string&clientIp) {

        DNSMessage response = queryHandler.buildResponse(queryMessg,ip4); 

        // 5. Serialize and send the response with sendto().

        std::vector<std::byte> serialized_mess = response.serialize(); 

        // send it with sendto () 
        ssize_t bytesSent = sendto(
            socketFileDescriptor, serialized_mess.data(), serialized_mess.size(), 0,
            (const sockaddr*)&client_addr, client_addr_len); 
            
            if (bytesSent < 0) {
            throw std::system_error(errno, std::generic_category(), "recvfrom"); // following error format above from code given
        }
        // //
        // // You may want to ignore malformed packets rather than crashing.
        // (void) queryHandler;
        // throw std::runtime_error("TODO: implement DNS server loop");
            }

    }

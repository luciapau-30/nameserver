#include "DnsServer.h"

#include <cerrno>
#include <stdexcept>
#include <system_error>

#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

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
    // 2. Deserialize the packet into a DNSMessage.
    // 3. Convert the client socket address into a dotted-decimal IP string.
    // 4. Ask DnsQueryHandler to build a response.
    // 5. Serialize and send the response with sendto().
    //
    // You may want to ignore malformed packets rather than crashing.
    (void) queryHandler;
    throw std::runtime_error("TODO: implement DNS server loop");
}

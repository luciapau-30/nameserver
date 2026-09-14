CXX = g++
CXXFLAGS = -std=c++20 -Wall -Wextra -pedantic

DNS_DIR = DNS
INCLUDES = -I. -I$(DNS_DIR) -I$(DNS_DIR)/Serialization

DNS_SRC = \
	$(DNS_DIR)/DNSMessage.cpp \
	$(DNS_DIR)/DNSHeader.cpp \
	$(DNS_DIR)/DNSQuestion.cpp \
	$(DNS_DIR)/DNSResourceRecord.cpp \
	$(DNS_DIR)/DNSDomainName.cpp \
	$(DNS_DIR)/Serialization/DNSSerializationBuffer.cpp \
	$(DNS_DIR)/Serialization/DNSDeserializationBuffer.cpp

SRC = \
	nameserver.cpp \
	NameServerApp.cpp \
	NameServerConfig.cpp \
	DnsServer.cpp \
	DnsQueryHandler.cpp \
	RoundRobinLoadBalancer.cpp \
	GeolocationLoadBalancer.cpp \
	NetworkTopology.cpp \
	TopologyParser.cpp \
	NameServerLogger.cpp

OBJ = $(SRC:.cpp=.o) $(DNS_SRC:.cpp=.o)

.PHONY: all clean

all: nameserver

nameserver: $(OBJ)
	$(CXX) $(CXXFLAGS) $(INCLUDES) $^ -o $@

%.o: %.cpp
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

clean:
	rm -f $(OBJ) nameserver

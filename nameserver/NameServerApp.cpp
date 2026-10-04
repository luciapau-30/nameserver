#include "NameServerApp.h"

#include "DnsQueryHandler.h"
#include "DnsServer.h"
#include "GeolocationLoadBalancer.h"
#include "ILoadBalancer.h"
#include "NameServerConfig.h"
#include "NameServerLogger.h"
#include "RoundRobinLoadBalancer.h"

#include <exception>
#include <iostream>
#include <memory>

int NameServerApp::run(int argc, char* argv[]) {
    try {

        // parse command line, create logger etc . logger records succesfull queries in atext file 
        const NameServerConfig config = NameServerConfig::parseFromCommandLine(argc, argv);
        NameServerLogger logger(config.logFileName);

        std::unique_ptr<ILoadBalancer> loadBalancer;

        /// if round robin was chosen, use that one, else us the other 
        if (config.roundRobinIpListFilePath.has_value()) {
            loadBalancer = std::make_unique<RoundRobinLoadBalancer>(*config.roundRobinIpListFilePath);
        } else {
            loadBalancer = std::make_unique<GeolocationLoadBalancer>(*config.networkTopologyFilePath);
        }

        
        DnsQueryHandler queryHandler(config.domainName, *loadBalancer, logger);
        DnsServer server(config, queryHandler);
        server.run();
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

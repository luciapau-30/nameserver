#include "NameServerLogger.h"

#include <stdexcept>

NameServerLogger::NameServerLogger(const std::string& logFilePath) : output(logFilePath, std::ios::trunc) {
    if (!output.is_open()) {
        throw std::runtime_error("Unable to open log file");
    }
}


/// logFileName is the name of file 
// .bindIp = requireOption("--ip"),
//         .bindPort = parsePort(requireOption("--port")),
//         .domainName = requireOption("--domain"),
//         .logFileName = requireOption("--log-file-name"),
// 
// from header :
//     void logResolution(const std::string& clientIp, const std::string& queryName, const std::string& responseIp);

void NameServerLogger::logResolution(const std::string&clientIp, const std::string& queryName, const std::string& responseIp) {
    // TODO: Append one line per successful query in the format
    // <client-ip> <query-name> <response-ip>
    // Remember that invalid queries should not be logged.
    
    // output.open(logFileName, std::ios::trunc);

    output << clientIp << " " 
    << queryName << " " 
    << responseIp << 
    std::endl;

    output.flush(); 

    // throw std::runtime_error("TODO: implement nameserver logging");
    
}

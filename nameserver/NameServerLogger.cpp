#include "NameServerLogger.h"

#include <stdexcept>

NameServerLogger::NameServerLogger(const std::string& logFilePath) : output(logFilePath, std::ios::trunc) {
    if (!output.is_open()) {
        throw std::runtime_error("Unable to open log file");
    }
}

void NameServerLogger::logResolution(const std::string&, const std::string&, const std::string&) {
    // TODO: Append one line per successful query in the format
    // <client-ip> <query-name> <response-ip>
    // Remember that invalid queries should not be logged.
    throw std::runtime_error("TODO: implement nameserver logging");
}

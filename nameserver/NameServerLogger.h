#ifndef NAMESERVER_NAMESERVERLOGGER_H
#define NAMESERVER_NAMESERVERLOGGER_H

#include <fstream>
#include <string>

class NameServerLogger {
public:
    explicit NameServerLogger(const std::string& logFilePath);
    void logResolution(const std::string& clientIp, const std::string& queryName, const std::string& responseIp);

private:
    std::ofstream output; /// file log to be writtten in
};

#endif

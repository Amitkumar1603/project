#ifndef LOGGER_H
#define LOGGER_H

#include <mutex>
#include <string>

class Logger {
private:
    Logger() = default;
    std::mutex logMutex;

public:
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;

    static Logger& getInstance();
    void log(const std::string& message);
};

#endif

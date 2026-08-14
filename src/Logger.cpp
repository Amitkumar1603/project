#include <ctime>
#include <fstream>
#include <iostream>
#include "Logger.h"

Logger& Logger::getInstance() {
    static Logger instance;
    return instance;
}

void Logger::log(const std::string& message) {
    std::lock_guard<std::mutex> lock(logMutex);
    std::ofstream logFile("data/system.log", std::ios::app);

    std::time_t now = std::time(nullptr);
    std::string timestamp = std::ctime(&now);
    if (!timestamp.empty() && timestamp.back() == '\n') {
        timestamp.pop_back();
    }

    std::string formatted = "[" + timestamp + "] " + message;
    std::cout << formatted << "\n";
    if (logFile.is_open()) {
        logFile << formatted << '\n';
    }
}

#include "utils/Logger.h"
#include <iostream>
#include <ctime>
#include <iomanip>
#include <sstream>

namespace fertilization {

Logger::Logger() : minLevel(Level::INFO) {}

Logger::~Logger() {
    close();
}

Logger& Logger::getInstance() {
    static Logger instance;
    return instance;
}

bool Logger::initialize(const std::string& logFilePath, Level level) {
    std::lock_guard<std::mutex> lock(logMutex);

    logFile.open(logFilePath, std::ios::app);
    if (!logFile.is_open()) {
        std::cerr << "Error: Cannot open log file: " << logFilePath << std::endl;
        return false;
    }

    minLevel = level;

    // Write initialization message directly (don't call log() to avoid deadlock)
    if (logFile.is_open()) {
        std::string timestamp = getCurrentTimestamp();
        std::string logLine = "[" + timestamp + "] [INFO ] Logger initialized";
        std::cout << logLine << std::endl;
        logFile << logLine << std::endl;
        logFile.flush();
    }

    return true;
}

void Logger::debug(const std::string& message) {
    log(Level::DEBUG, message);
}

void Logger::info(const std::string& message) {
    log(Level::INFO, message);
}

void Logger::warning(const std::string& message) {
    log(Level::WARNING, message);
}

void Logger::error(const std::string& message) {
    log(Level::ERROR, message);
}

void Logger::log(Level level, const std::string& message) {
    if (level < minLevel) {
        return;
    }

    std::lock_guard<std::mutex> lock(logMutex);

    std::string timestamp = getCurrentTimestamp();
    std::string levelStr = levelToString(level);
    std::string logLine = "[" + timestamp + "] [" + levelStr + "] " + message;

    // Write to console
    if (level >= Level::WARNING) {
        std::cerr << logLine << std::endl;
    } else {
        std::cout << logLine << std::endl;
    }

    // Write to file
    if (logFile.is_open()) {
        logFile << logLine << std::endl;
        logFile.flush();
    }
}

void Logger::setLevel(Level level) {
    minLevel = level;
}

void Logger::close() {
    std::lock_guard<std::mutex> lock(logMutex);

    if (logFile.is_open()) {
        log(Level::INFO, "Logger closing");
        logFile.close();
    }
}

std::string Logger::levelToString(Level level) const {
    switch (level) {
        case Level::DEBUG:   return "DEBUG";
        case Level::INFO:    return "INFO ";
        case Level::WARNING: return "WARN ";
        case Level::ERROR:   return "ERROR";
        default:             return "UNKNOWN";
    }
}

std::string Logger::getCurrentTimestamp() const {
    auto now = std::time(nullptr);
    auto tm = *std::localtime(&now);

    std::ostringstream oss;
    oss << std::put_time(&tm, "%Y-%m-%d %H:%M:%S");
    return oss.str();
}

} // namespace fertilization

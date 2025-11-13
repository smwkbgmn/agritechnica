#ifndef FERTILIZATION_LOGGER_H
#define FERTILIZATION_LOGGER_H

#include <string>
#include <fstream>
#include <mutex>

namespace fertilization {

/**
 * Logger
 *
 * Simple logging utility for debugging and monitoring.
 */
class Logger {
public:
    enum class Level {
        DEBUG,
        INFO,
        WARNING,
        ERROR
    };

    static Logger& getInstance();

    // Initialize logger with output file
    bool initialize(const std::string& logFile, Level minLevel = Level::INFO);

    // Log messages
    void debug(const std::string& message);
    void info(const std::string& message);
    void warning(const std::string& message);
    void error(const std::string& message);

    // Generic log with level
    void log(Level level, const std::string& message);

    // Set minimum logging level
    void setLevel(Level level);

    // Close logger
    void close();

private:
    Logger();
    ~Logger();

    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;

    std::ofstream logFile;
    Level minLevel;
    std::mutex logMutex;

    std::string levelToString(Level level) const;
    std::string getCurrentTimestamp() const;
};

// Convenience macros
#define LOG_DEBUG(msg) fertilization::Logger::getInstance().debug(msg)
#define LOG_INFO(msg) fertilization::Logger::getInstance().info(msg)
#define LOG_WARNING(msg) fertilization::Logger::getInstance().warning(msg)
#define LOG_ERROR(msg) fertilization::Logger::getInstance().error(msg)

} // namespace fertilization

#endif // FERTILIZATION_LOGGER_H

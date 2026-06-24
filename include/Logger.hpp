#pragma once

#include <iostream>
#include <string_view>
#include <chrono>
#include <iomanip>

enum class LogLevel {
    DEBUG,
    INFO,
    WARN,
    CRITICAL
};

class Logger {
public:
    static inline void log(LogLevel level, std::string_view component, std::string_view message) noexcept {
        auto now = std::chrono::system_clock::now();
        auto in_time_t = std::chrono::system_clock::to_time_t(now);
        auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(now.time_since_epoch()) % 1000;

        std::cout << "[" << std::put_time(std::localtime(&in_time_t), "%Y-%m-%d %H:%M:%S") 
                << "." << std::setfill('0') << std::setw(3) << ms.count() << "] "
                << "[" << to_string(level) << "] "
                << "[" << component << "] "
                << message << "\n";
                
        std::cout << std::setfill(' ');
    }

private:
    static constexpr std::string_view to_string(LogLevel level) noexcept {
        switch (level) {
            case LogLevel::DEBUG:    return "DEBUG";
            case LogLevel::INFO:     return "INFO";
            case LogLevel::WARN:     return "WARN";
            case LogLevel::CRITICAL: return "CRIT";
        }
        return "UNKNOWN";
    }
};
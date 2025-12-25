#pragma once

#include <string>
#include <iostream>

namespace Core {

    enum class LogLevel {
        Info,
        Warning,
        Error,
        Fatal
    };

    class Logger {
    public:
        static void Log(LogLevel level, const std::string& message, const char* file, int line);
    };

}

// Macros for easy logging
#define LOG_INFO(msg) Core::Logger::Log(Core::LogLevel::Info, msg, __FILE__, __LINE__)
#define LOG_WARN(msg) Core::Logger::Log(Core::LogLevel::Warning, msg, __FILE__, __LINE__)
#define LOG_ERROR(msg) Core::Logger::Log(Core::LogLevel::Error, msg, __FILE__, __LINE__)
#define LOG_FATAL(msg) Core::Logger::Log(Core::LogLevel::Fatal, msg, __FILE__, __LINE__)

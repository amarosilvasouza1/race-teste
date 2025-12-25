#include "Logger.h"
#include <iostream>
#include <cstdlib> // For exit()

namespace Core {

    void Logger::Log(LogLevel level, const std::string& message, const char* file, int line) {
        std::string levelStr;
        std::string colorCode;

        switch (level) {
            case LogLevel::Info:
                levelStr = "[INFO]";
                colorCode = "\033[32m"; // Green
                break;
            case LogLevel::Warning:
                levelStr = "[WARN]";
                colorCode = "\033[33m"; // Yellow
                break;
            case LogLevel::Error:
                levelStr = "[ERROR]";
                colorCode = "\033[31m"; // Red
                break;
            case LogLevel::Fatal:
                levelStr = "[FATAL]";
                colorCode = "\033[41m"; // Red Background
                break;
        }

        // Reset color at the end
        std::cout << colorCode << levelStr << " " << file << ":" << line << " - " << message << "\033[0m" << std::endl;

        if (level == LogLevel::Fatal) {
            // In a real app we might show a message box here
            std::cerr << "Fatal error occurred. Terminating." << std::endl;
            exit(EXIT_FAILURE);
        }
    }

}

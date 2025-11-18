#include "common/log/LogManager.h"
#include <cstdarg>
#include <cstdio>
#include <iomanip>
#include <iostream>

LogManager::LogManager(const std::string& filename, LogLevel level) 
    : logFileName(filename), currentLevel(level) {
    logFile.open(logFileName, std::ios::app);
}

LogManager::~LogManager() {
    if (logFile.is_open()) {
        logFile.close();
    }
}

std::string LogManager::getCurrentTime() {
    time_t now = time(0);
    struct tm tstruct;
    char buf[80];
    localtime_s(&tstruct, &now);
    strftime(buf, sizeof(buf), "%Y-%m-%d %X", &tstruct);
    return buf;
}

std::string LogManager::levelToString(LogLevel level) {
    switch (level) {
    case LOG_DEBUG:
        return "DEBUG";
    case LOG_INFO:
        return "INFO";
    case LOG_WARNING:
        return "WARNING";
    case LOG_ERROR:
        return "ERROR";
    default:
        return "UNKNOWN";
    }
}

void LogManager::debug(const char* format, ...) {
    if (currentLevel > LOG_DEBUG || !logFile.is_open()) {
        return;
    }

    va_list args;
    va_start(args, format);
    char buffer[1024];
    vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);

    std::string logEntry = "[" + getCurrentTime() + "] [" + levelToString(LOG_DEBUG) + "] " + buffer + "\n";
    logFile << logEntry;
    logFile.flush();
    
    // 同时输出到控制台
    std::cout << logEntry;
}

void LogManager::info(const char* format, ...) {
    if (currentLevel > LOG_INFO || !logFile.is_open()) {
        return;
    }

    va_list args;
    va_start(args, format);
    char buffer[1024];
    vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);

    std::string logEntry = "[" + getCurrentTime() + "] [" + levelToString(LOG_INFO) + "] " + buffer + "\n";
    logFile << logEntry;
    logFile.flush();
    
    // 同时输出到控制台
    std::cout << logEntry;
}

void LogManager::warning(const char* format, ...) {
    if (currentLevel > LOG_WARNING || !logFile.is_open()) {
        return;
    }

    va_list args;
    va_start(args, format);
    char buffer[1024];
    vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);

    std::string logEntry = "[" + getCurrentTime() + "] [" + levelToString(LOG_WARNING) + "] " + buffer + "\n";
    logFile << logEntry;
    logFile.flush();
    
    // 同时输出到控制台
    std::cout << logEntry;
}

void LogManager::error(const char* format, ...) {
    if (currentLevel > LOG_ERROR || !logFile.is_open()) {
        return;
    }

    va_list args;
    va_start(args, format);
    char buffer[1024];
    vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);

    std::string logEntry = "[" + getCurrentTime() + "] [" + levelToString(LOG_ERROR) + "] " + buffer + "\n";
    logFile << logEntry;
    logFile.flush();
    
    // 同时输出到控制台
    std::cerr << logEntry;
}

void LogManager::setLogLevel(LogLevel level) {
    currentLevel = level;
}

void LogManager::setLogFileName(const std::string& filename) {
    if (logFile.is_open()) {
        logFile.close();
    }
    logFileName = filename;
    logFile.open(logFileName, std::ios::app);
}
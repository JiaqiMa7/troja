#ifndef LOG_MANAGER_H
#define LOG_MANAGER_H

#include <fstream>
#include <string>
#include <ctime>

/**
 * @brief 日志管理类
 * 
 * 提供日志记录功能，支持不同级别的日志输出
 */
class LogManager {
public:
    /**
     * @brief 日志级别枚举
     */
    enum LogLevel {
        LOG_DEBUG = 0,
        LOG_INFO = 1,
        LOG_WARNING = 2,
        LOG_ERROR = 3
    };

private:
    std::ofstream logFile;        // 日志文件流
    LogLevel currentLevel;        // 当前日志级别
    std::string logFileName;      // 日志文件名

    /**
     * @brief 获取当前时间字符串
     * @return 格式化的当前时间字符串
     */
    std::string getCurrentTime();

    /**
     * @brief 将日志级别转换为字符串
     * @param level 日志级别
     * @return 对应的字符串表示
     */
    std::string levelToString(LogLevel level);

public:
    /**
     * @brief 构造函数
     * @param filename 日志文件名
     * @param level 日志级别
     */
    LogManager(const std::string& filename = "application.log", LogLevel level = LOG_INFO);

    /**
     * @brief 析构函数
     */
    ~LogManager();

    /**
     * @brief 记录调试日志
     * @param format 格式化字符串
     * @param ... 可变参数
     */
    void debug(const char* format, ...);

    /**
     * @brief 记录信息日志
     * @param format 格式化字符串
     * @param ... 可变参数
     */
    void info(const char* format, ...);

    /**
     * @brief 记录警告日志
     * @param format 格式化字符串
     * @param ... 可变参数
     */
    void warning(const char* format, ...);

    /**
     * @brief 记录错误日志
     * @param format 格式化字符串
     * @param ... 可变参数
     */
    void error(const char* format, ...);

    /**
     * @brief 设置日志级别
     * @param level 新的日志级别
     */
    void setLogLevel(LogLevel level);

    /**
     * @brief 设置日志文件名
     * @param filename 新的日志文件名
     */
    void setLogFileName(const std::string& filename);
};

#endif // LOG_MANAGER_H
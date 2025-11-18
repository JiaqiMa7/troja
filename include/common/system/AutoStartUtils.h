#ifndef AUTO_START_UTILS_H
#define AUTO_START_UTILS_H

#include <windows.h>
#include "common/log/LogManager.h"

/**
 * @brief 自启动管理工具类
 * 
 * 提供程序自启动功能，包括注册表自启动和启动文件夹自启动
 */
class AutoStartUtils {
private:
    LogManager& log;  // 日志实例引用

    /**
     * @brief 获取启动文件夹路径
     * @param path 存储路径的缓冲区
     * @param maxLen 缓冲区最大长度
     * @return 获取成功返回true，否则返回false
     */
    bool getStartupPath(char* path, int maxLen);

public:
    /**
     * @brief 构造函数
     * @param logInst 日志管理器实例引用
     */
    AutoStartUtils(LogManager& logInst);

    /**
     * @brief 析构函数
     */
    ~AutoStartUtils();

    /**
     * @brief 复制程序到启动文件夹实现自启动
     * @return 设置成功返回true，否则返回false
     */
    bool copyToStartup();

    /**
     * @brief 设置注册表自启动项
     * @param keyName 注册表键名
     * @param exePath 可执行文件路径
     * @return 设置成功返回true，否则返回false
     */
    bool setRegAutoStart(const char* keyName, const char* exePath);

    /**
     * @brief 移除注册表自启动项
     * @param keyName 注册表键名
     * @return 移除成功返回true，否则返回false
     */
    bool removeRegAutoStart(const char* keyName);
};

#endif // AUTO_START_UTILS_H
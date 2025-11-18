#ifndef SYSTEM_INFO_UTILS_H
#define SYSTEM_INFO_UTILS_H

#include <windows.h>
#include <string>

/**
 * @brief 系统信息工具类
 * 
 * 提供获取系统信息的功能，如主机名、IP地址等
 */
class SystemInfoUtils {
public:
    /**
     * @brief 构造函数
     */
    SystemInfoUtils();

    /**
     * @brief 析构函数
     */
    ~SystemInfoUtils();

    /**
     * @brief 获取本地主机名
     * @param hostname 存储主机名的缓冲区
     * @param size 缓冲区大小
     * @return 获取成功返回true，否则返回false
     */
    bool getHostname(char* hostname, int size);

    /**
     * @brief 获取本地IP地址
     * @param ipAddr 存储IP地址的缓冲区
     * @param size 缓冲区大小
     * @return 获取成功返回true，否则返回false
     */
    bool getLocalIP(char* ipAddr, int size);

    /**
     * @brief 获取系统用户名
     * @param username 存储用户名的缓冲区
     * @param size 缓冲区大小
     * @return 获取成功返回true，否则返回false
     */
    bool getUsername(char* username, int size);

    /**
     * @brief 获取系统版本信息
     * @return 系统版本字符串
     */
    std::string getOSVersion();
};

#endif // SYSTEM_INFO_UTILS_H
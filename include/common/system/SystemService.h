#ifndef SYSTEM_SERVICE_H
#define SYSTEM_SERVICE_H

#include <windows.h>
#include "common/log/LogManager.h"

// 前向声明
class SocketManager;

/**
 * @brief 系统服务管理类
 * 
 * 提供Windows服务的安装、卸载、启动和停止功能
 */
class SystemService {
private:
    LogManager& log;              // 日志实例引用
    SERVICE_STATUS serviceStatus; // 服务状态
    SERVICE_STATUS_HANDLE statusHandle; // 服务状态句柄

    /**
     * @brief 安装服务
     * @param serviceName 服务名称
     * @param displayName 服务显示名称
     * @param binaryPath 服务程序路径
     * @return 安装成功返回true，否则返回false
     */
    bool installService(const wchar_t* serviceName, const wchar_t* displayName, const wchar_t* binaryPath);

    /**
     * @brief 卸载服务
     * @param serviceName 服务名称
     * @return 卸载成功返回true，否则返回false
     */
    bool uninstallService(const wchar_t* serviceName);

public:
    /**
     * @brief 构造函数
     * @param logInst 日志管理器实例引用
     */
    SystemService(LogManager& logInst);

    /**
     * @brief 析构函数
     */
    ~SystemService();

    /**
     * @brief 启动服务
     * @param serviceName 服务名称
     * @return 启动成功返回true，否则返回false
     */
    bool startService(const wchar_t* serviceName);

    /**
     * @brief 停止服务
     * @param serviceName 服务名称
     * @return 停止成功返回true，否则返回false
     */
    bool stopService(const wchar_t* serviceName);

    /**
     * @brief 检查服务是否存在
     * @param serviceName 服务名称
     * @return 存在返回true，否则返回false
     */
    bool isServiceInstalled(const wchar_t* serviceName);

    /**
     * @brief 获取服务状态
     * @param serviceName 服务名称
     * @return 服务状态DWORD值
     */
    DWORD getServiceStatus(const wchar_t* serviceName);

    /**
     * @brief 安装Windows服务
     * @param serviceName 服务名称
     * @param displayName 服务显示名称
     * @return 安装成功返回true，否则返回false
     */
    bool install(const wchar_t* serviceName, const wchar_t* displayName);

    /**
     * @brief 卸载Windows服务
     * @param serviceName 服务名称
     * @return 卸载成功返回true，否则返回false
     */
    bool uninstall(const wchar_t* serviceName);

    /**
     * @brief 服务主函数
     * @param argc 参数数量
     * @param argv 参数数组
     */
    void serviceMain(DWORD argc, LPWSTR* argv);

    /**
     * @brief 服务控制处理函数
     * @param ctrlCode 控制码
     */
    void serviceCtrlHandler(DWORD ctrlCode);
};

// 全局函数声明
void WINAPI ServiceMain(DWORD argc, LPWSTR* argv);
void WINAPI ServiceCtrlHandler(DWORD ctrlCode);

#endif // SYSTEM_SERVICE_H
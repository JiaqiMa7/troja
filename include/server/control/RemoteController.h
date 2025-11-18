#ifndef REMOTE_CONTROLLER_H
#define REMOTE_CONTROLLER_H

#include "server/control/ScreenCapturer.h"
#include "server/control/InputSimulator.h"
#include "common/network/SocketManager.h"
#include "common/log/LogManager.h"
#include <thread>
#include <atomic>

/**
 * @brief 远程控制器类
 * 
 * 整合屏幕捕获、输入模拟和网络通信功能，实现完整的远程控制逻辑
 */
class RemoteController {
private:
    ScreenCapturer screenCapturer;      // 屏幕捕获器
    InputSimulator inputSimulator;      // 输入模拟器
    SocketManager* socketManager;       // Socket管理器
    LogManager* logger;                 // 日志管理器
    std::atomic<bool> isRunning;        // 运行状态标记
    std::thread captureThread;          // 屏幕捕获线程
    int captureInterval;                // 屏幕捕获间隔（毫秒）

    /**
     * @brief 屏幕捕获线程函数
     */
    void captureScreenThread();

    /**
     * @brief 处理接收到的命令
     * @param cmdType 命令类型
     * @param data 命令数据
     * @param dataLen 数据长度
     */
    void processCommand(int cmdType, const char* data, int dataLen);

public:
    /**
     * @brief 构造函数
     * @param socketMgr Socket管理器实例
     * @param logMgr 日志管理器实例
     */
    RemoteController(SocketManager* socketMgr, LogManager* logMgr);

    /**
     * @brief 析构函数
     */
    ~RemoteController();

    /**
     * @brief 启动远程控制服务
     * @return 启动成功返回true，否则返回false
     */
    bool start();

    /**
     * @brief 停止远程控制服务
     */
    void stop();

    /**
     * @brief 设置屏幕捕获间隔
     * @param interval 捕获间隔（毫秒）
     */
    void setCaptureInterval(int interval);

    /**
     * @brief 处理网络数据
     * @return 处理成功返回true，否则返回false
     */
    bool processNetworkData();
};

#endif // REMOTE_CONTROLLER_H
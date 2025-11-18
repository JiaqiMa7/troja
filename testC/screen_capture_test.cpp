#include "server/control/ScreenCapturer.h"
#include "common/network/SocketManager.h"
#include "common/log/LogManager.h"
#include <iostream>
#include <thread>
#include <chrono>

/**
 * @brief 屏幕捕获测试程序
 * 
 * 用于测试ScreenCapturer类的基本功能
 */

// 全局日志管理器指针
LogManager* g_logger = nullptr;

int main() {
    LogManager logger("screen_capture_test.log", LogManager::LOG_DEBUG);
    g_logger = &logger;
    
    logger.info("开始屏幕捕获测试");
    
    // 创建Socket管理器
    SocketManager socketMgr;
    
    // 创建屏幕捕获器
    ScreenCapturer capturer;
    
    logger.info("屏幕分辨率: %d x %d", capturer.getScreenWidth(), capturer.getScreenHeight());
    
    // 启动服务器
    if (!socketMgr.startServer()) {
        logger.error("无法启动服务器");
        return -1;
    }
    
    logger.info("服务器启动成功，等待客户端连接...");
    
    // 等待客户端连接
    if (!socketMgr.getConnectionStatus()) {
        logger.error("客户端连接失败");
        return -1;
    }
    
    logger.info("客户端已连接，开始屏幕捕获测试");
    
    // 进行几次屏幕捕获测试
    for (int i = 0; i < 5; i++) {
        if (capturer.captureAndSend(socketMgr)) {
            logger.info("第%d次屏幕捕获并发送成功", i+1);
        } else {
            logger.error("第%d次屏幕捕获失败", i+1);
        }
        
        // 等待一段时间再进行下一次捕获
        std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    }
    
    socketMgr.closeConnection();
    logger.info("屏幕捕获测试完成");
    
    return 0;
}
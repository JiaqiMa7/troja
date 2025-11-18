#include "server/control/ScreenCapturer.h"
#include "common/log/LogManager.h"
#include <iostream>
#include <fstream>

/**
 * @brief 简单屏幕捕获测试程序
 * 
 * 用于测试ScreenCapturer类的基本功能，不涉及网络传输
 */

// 全局日志管理器指针
LogManager* g_logger = nullptr;

int main() {
    LogManager logger("simple_screen_capture_test.log", LogManager::LOG_DEBUG);
    g_logger = &logger;
    
    logger.info("开始简单屏幕捕获测试");
    
    // 创建屏幕捕获器
    ScreenCapturer capturer;
    
    logger.info("屏幕分辨率: %d x %d", capturer.getScreenWidth(), capturer.getScreenHeight());
    
    // 测试是否成功初始化
    // 注意：这个测试不涉及网络传输，只是验证屏幕捕获功能本身
    
    if (capturer.getScreenWidth() > 0 && capturer.getScreenHeight() > 0) {
        logger.info("屏幕捕获器初始化成功");
        return 0;
    } else {
        logger.error("屏幕捕获器初始化失败");
        return -1;
    }
}
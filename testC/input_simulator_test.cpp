#include "server/control/InputSimulator.h"
#include "common/log/LogManager.h"
#include <iostream>
#include <thread>
#include <chrono>

/**
 * @brief 输入模拟测试程序
 * 
 * 用于测试InputSimulator类的基本功能
 */

int main() {
    LogManager logger("input_simulator_test.log", LogManager::LOG_DEBUG);
    logger.info("开始输入模拟测试");
    
    // 创建输入模拟器
    InputSimulator simulator;
    
    logger.info("移动鼠标到坐标(100, 100)");
    if (simulator.moveMouse(100, 100)) {
        logger.info("鼠标移动成功");
    } else {
        logger.error("鼠标移动失败");
    }
    
    std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    
    logger.info("模拟鼠标左键点击");
    if (simulator.leftMouseClick()) {
        logger.info("鼠标左键点击成功");
    } else {
        logger.error("鼠标左键点击失败");
    }
    
    std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    
    logger.info("模拟按下并释放A键");
    if (simulator.pressKey(0x41)) {  // A键的虚拟键码
        logger.info("A键按下并释放成功");
    } else {
        logger.error("A键操作失败");
    }
    
    std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    
    logger.info("模拟输入文本'Hello World'");
    if (simulator.inputText("Hello World")) {
        logger.info("文本输入成功");
    } else {
        logger.error("文本输入失败");
    }
    
    logger.info("输入模拟测试完成");
    
    return 0;
}
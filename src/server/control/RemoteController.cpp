#include "server/control/RemoteController.h"
#include <chrono>
#include <thread>

RemoteController::RemoteController(SocketManager* socketMgr, LogManager* logMgr) 
    : socketManager(socketMgr), logger(logMgr), isRunning(false), captureInterval(100) {
}

RemoteController::~RemoteController() {
    stop();
}

void RemoteController::captureScreenThread() {
    logger->info("屏幕捕获线程启动");
    
    while (isRunning) {
        if (socketManager->getConnectionStatus()) {
            if (!screenCapturer.captureAndSend(*socketManager)) {
                logger->error("屏幕捕获或发送失败");
            }
        }
        
        // 休眠指定时间
        std::this_thread::sleep_for(std::chrono::milliseconds(captureInterval));
    }
    
    logger->info("屏幕捕获线程结束");
}

bool RemoteController::start() {
    if (!socketManager || !logger) {
        return false;
    }
    
    isRunning = true;
    
    // 启动屏幕捕获线程
    captureThread = std::thread(&RemoteController::captureScreenThread, this);
    
    logger->info("远程控制器启动成功");
    return true;
}

void RemoteController::stop() {
    isRunning = false;
    
    if (captureThread.joinable()) {
        captureThread.join();
    }
    
    logger->info("远程控制器已停止");
}

void RemoteController::setCaptureInterval(int interval) {
    captureInterval = interval;
}

bool RemoteController::processNetworkData() {
    if (!socketManager->getConnectionStatus()) {
        return false;
    }
    
    // 接收命令类型
    int cmdType;
    int result = socketManager->recvData((char*)&cmdType, sizeof(cmdType));
    if (result <= 0) {
        logger->error("接收命令类型失败");
        return false;
    }
    
    // 接收数据长度
    int dataLen;
    result = socketManager->recvData((char*)&dataLen, sizeof(dataLen));
    if (result <= 0) {
        logger->error("接收数据长度失败");
        return false;
    }
    
    // 如果有数据，接收数据
    char* data = nullptr;
    if (dataLen > 0) {
        data = new char[dataLen];
        result = socketManager->recvData(data, dataLen);
        if (result <= 0) {
            logger->error("接收数据失败");
            delete[] data;
            return false;
        }
    }
    
    // 处理命令
    processCommand(cmdType, data, dataLen);
    
    // 清理内存
    if (data) {
        delete[] data;
    }
    
    return true;
}

void RemoteController::processCommand(int cmdType, const char* data, int dataLen) {
    switch (cmdType) {
        case 0x02: // 输入指令
            if (dataLen >= 3 * sizeof(int)) {
                int* inputData = (int*)data;
                int inputType = inputData[0];
                int param1 = inputData[1];
                int param2 = inputData[2];
                
                switch (inputType) {
                    case 1: // 鼠标移动
                        inputSimulator.moveMouse(param1, param2);
                        logger->info("处理鼠标移动命令: (%d, %d)", param1, param2);
                        break;
                    case 2: // 鼠标左键点击
                        inputSimulator.leftMouseClick();
                        logger->info("处理鼠标左键点击命令");
                        break;
                    case 3: // 鼠标右键点击
                        inputSimulator.rightMouseClick();
                        logger->info("处理鼠标右键点击命令");
                        break;
                    case 4: // 键盘按键
                        inputSimulator.pressKey((WORD)param1);
                        logger->info("处理键盘按键命令: %d", param1);
                        break;
                }
            }
            break;
            
        case 0x03: // Telnet命令
            if (data && dataLen > 0) {
                // 这里应该将命令转发给Telnet处理模块
                logger->info("接收到Telnet命令，长度: %d", dataLen);
            }
            break;
            
        default:
            logger->warning("未知命令类型: 0x%02X", cmdType);
            break;
    }
}
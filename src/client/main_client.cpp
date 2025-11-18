#include "client/ui/ClientUI.h"
#include "common/network/SocketManager.h"
#include "common/log/LogManager.h"
#include <iostream>

/**
 * @brief 主客户端程序
 * 
 * 远程控制客户端主程序
 */

int main() {
    LogManager logger("client.log", LogManager::LOG_DEBUG);
    logger.info("远程控制客户端启动");
    
    // 创建客户端UI
    ClientUI clientUI;
    
    logger.info("显示连接配置界面");
    clientUI.showConnectDialog();
    
    // 创建Socket管理器（客户端模式）
    SocketManager socketMgr;
    
    logger.info("连接到服务器 %s:%d", 
                clientUI.getServerIP().c_str(), 
                clientUI.getServerPort());
    
    // TODO: 实现客户端连接逻辑
    // 这里需要实现客户端连接服务器的逻辑
    
    logger.info("显示主控制界面");
    clientUI.showMainWindow();
    
    // TODO: 实现远程控制逻辑
    // 这里需要实现发送控制命令和接收屏幕数据的逻辑
    
    logger.info("远程控制客户端结束");
    
    return 0;
}
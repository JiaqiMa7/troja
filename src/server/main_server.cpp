#include "server/control/RemoteController.h"
#include "common/network/SocketManager.h"
#include "common/log/LogManager.h"
#include <iostream>

/**
 * @brief 主服务端程序
 * 
 * 远程控制服务端主程序
 */

int main() {
    LogManager logger("server.log", LogManager::LOG_DEBUG);
    logger.info("远程控制服务端启动");
    
    // 创建Socket管理器
    SocketManager socketMgr;
    
    // 创建远程控制器
    RemoteController controller(&socketMgr, &logger);
    
    logger.info("启动服务器");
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
    
    logger.info("客户端已连接，启动远程控制服务");
    
    // 启动远程控制服务
    if (!controller.start()) {
        logger.error("无法启动远程控制服务");
        return -1;
    }
    
    logger.info("远程控制服务启动成功，开始处理网络数据");
    
    // 处理网络数据
    while (socketMgr.getConnectionStatus()) {
        controller.processNetworkData();
    }
    
    // 停止远程控制服务
    controller.stop();
    
    socketMgr.closeConnection();
    logger.info("远程控制服务端结束");
    
    return 0;
}
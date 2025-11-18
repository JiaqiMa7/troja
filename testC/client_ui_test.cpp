#include "client/ui/ClientUI.h"
#include "common/log/LogManager.h"
#include <iostream>

/**
 * @brief 客户端UI测试程序
 * 
 * 用于测试ClientUI类的基本功能
 */

int main() {
    LogManager logger("client_ui_test.log", LogManager::LOG_DEBUG);
    logger.info("开始客户端UI测试");
    
    // 创建客户端UI
    ClientUI clientUI;
    
    logger.info("显示连接配置界面");
    clientUI.showConnectDialog();
    
    // 修改服务器信息
    clientUI.setServerIP("192.168.1.100");
    clientUI.setServerPort(9999);
    
    logger.info("更新服务器信息");
    logger.info("新的服务器IP: %s", clientUI.getServerIP().c_str());
    logger.info("新的服务器端口: %d", clientUI.getServerPort());
    
    logger.info("显示主控制界面");
    clientUI.showMainWindow();
    
    logger.info("客户端UI测试完成");
    
    return 0;
}
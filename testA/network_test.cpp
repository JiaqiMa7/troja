#include "common/network/SocketManager.h"
#include "common/network/PacketParser.h"
#include "common/crypto/CryptoUtils.h"
#include <iostream>
#include <thread>
#include <chrono>

int main() {
    std::cout << "开始测试网络模块..." << std::endl;

    // 测试SocketManager基本功能
    SocketManager server;
    
    std::cout << "启动服务器..." << std::endl;
    if (!server.startServer()) {
        std::cerr << "启动服务器失败!" << std::endl;
        return 1;
    }
    
    std::cout << "服务器启动成功，等待客户端连接..." << std::endl;
    
    // 等待一段时间以便进行手动测试
    std::this_thread::sleep_for(std::chrono::seconds(30));
    
    server.closeConnection();
    std::cout << "测试完成!" << std::endl;
    
    return 0;
}
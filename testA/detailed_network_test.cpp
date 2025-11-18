#include "common/network/SocketManager.h"
#include <iostream>
#include <string>

int main() {
    std::cout << "开始详细测试网络模块..." << std::endl;

    // 测试SocketManager基本功能
    SocketManager server;
    
    std::cout << "检查初始连接状态: " << (server.getConnectionStatus() ? "已连接" : "未连接") << std::endl;
    
    std::cout << "启动服务器..." << std::endl;
    bool result = server.startServer();
    std::cout << "服务器启动结果: " << (result ? "成功" : "失败") << std::endl;
    
    if (result) {
        std::cout << "连接状态: " << (server.getConnectionStatus() ? "已连接" : "未连接") << std::endl;
        
        // 测试发送数据
        const char* testData = "Hello, Network Test!";
        std::cout << "尝试发送测试数据: " << testData << std::endl;
        bool sendResult = server.sendData(testData, strlen(testData));
        std::cout << "发送结果: " << (sendResult ? "成功" : "失败") << std::endl;
        
        // 测试接收数据
        char recvBuffer[1024];
        std::cout << "尝试接收数据..." << std::endl;
        int recvLen = server.recvData(recvBuffer, sizeof(recvBuffer));
        if (recvLen > 0) {
            recvBuffer[recvLen] = '\0';
            std::cout << "接收到数据: " << recvBuffer << std::endl;
        } else {
            std::cout << "接收数据失败，错误码: " << recvLen << std::endl;
        }
        
        // 测试断线重连
        std::cout << "测试断线重连功能..." << std::endl;
        bool reconnectResult = server.reconnect();
        std::cout << "重连结果: " << (reconnectResult ? "成功" : "失败") << std::endl;
    }
    
    server.closeConnection();
    std::cout << "测试完成!" << std::endl;
    
    return 0;
}
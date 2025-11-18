#include "client/ui/ClientUI.h"
#include <iostream>

ClientUI::ClientUI() : serverIP("127.0.0.1"), serverPort(999) {
    // 默认连接本地服务器
}

ClientUI::~ClientUI() {
    // 析构函数
}

void ClientUI::showConnectDialog() {
    std::cout << "===== 远程连接配置 =====" << std::endl;
    std::cout << "服务器IP: " << serverIP << std::endl;
    std::cout << "服务器端口: " << serverPort << std::endl;
    std::cout << "========================" << std::endl;
}

void ClientUI::showMainWindow() {
    std::cout << "===== 远程控制界面 =====" << std::endl;
    std::cout << "已连接到服务器: " << serverIP << ":" << serverPort << std::endl;
    std::cout << "可以开始远程控制操作" << std::endl;
    std::cout << "========================" << std::endl;
}

void ClientUI::setServerIP(const std::string& ip) {
    serverIP = ip;
}

void ClientUI::setServerPort(int port) {
    serverPort = port;
}

std::string ClientUI::getServerIP() const {
    return serverIP;
}

int ClientUI::getServerPort() const {
    return serverPort;
}
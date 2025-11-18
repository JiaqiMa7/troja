#include "common/network/SocketManager.h"
#include "common/crypto/CryptoUtils.h"
#include <cstring>

SocketManager::SocketManager() : isConnected(false), serverSocket(INVALID_SOCKET), clientSocket(INVALID_SOCKET) {
    crypto = new CryptoUtils();
}

SocketManager::~SocketManager() {
    closeConnection();
    delete crypto;
}

bool SocketManager::initWinsock() {
    ZeroMemory(&wsaData, sizeof(WSADATA));
    if (WSAStartup(0x202, &wsaData) != 0) {
        // 调用日志模块记录错误
        return false;
    }
    return true;
}

bool SocketManager::bindAndListen() {
    sockaddr_in sockAddr;
    sockAddr.sin_family = AF_INET;
    sockAddr.sin_addr.s_addr = INADDR_ANY;
    sockAddr.sin_port = htons(MASTER_PORT);

    serverSocket = WSASocket(AF_INET, SOCK_STREAM, IPPROTO_TCP, NULL, 0, 0);
    if (serverSocket == INVALID_SOCKET) {
        WSACleanup();
        return false;
    }

    if (bind(serverSocket, (sockaddr*)&sockAddr, sizeof(sockAddr)) == SOCKET_ERROR) {
        closesocket(serverSocket);
        WSACleanup();
        return false;
    }

    if (listen(serverSocket, 1) == SOCKET_ERROR) {
        closesocket(serverSocket);
        WSACleanup();
        return false;
    }
    return true;
}

bool SocketManager::startServer() {
    if (!initWinsock() || !bindAndListen()) {
        return false;
    }
    // 阻塞等待客户端连接（后续可改为非阻塞）
    sockaddr_in clientAddr;
    int addrSize = sizeof(clientAddr);
    clientSocket = accept(serverSocket, (sockaddr*)&clientAddr, &addrSize);
    if (clientSocket == INVALID_SOCKET) {
        closesocket(serverSocket);
        WSACleanup();
        return false;
    }
    isConnected = true;
    return true;
}

bool SocketManager::sendData(const char* data, int len) {
    if (!isConnected) return false;
    // 加密数据
    char encryptedData[BUFFER_SIZE];
    int encryptLen = crypto->aesEncrypt(data, len, encryptedData, BUFFER_SIZE);
    if (encryptLen <= 0) return false;
    // 发送数据（先发送长度，再发送内容）
    send(clientSocket, (char*)&encryptLen, sizeof(int), 0);
    return send(clientSocket, encryptedData, encryptLen, 0) != SOCKET_ERROR;
}

int SocketManager::recvData(char* buffer, int maxLen) {
    if (!isConnected) return -1;
    int len = 0;
    // 先接收加密数据长度
    if (recv(clientSocket, (char*)&len, sizeof(int), 0) <= 0) return -1;
    if (len > maxLen) return -2;
    // 接收加密数据并解密
    char encryptedData[BUFFER_SIZE];
    if (recv(clientSocket, encryptedData, len, 0) <= 0) return -1;
    return crypto->aesDecrypt(encryptedData, len, buffer, maxLen);
}

bool SocketManager::reconnect() {
    closeConnection();
    return startServer();
}

void SocketManager::closeConnection() {
    if (clientSocket != INVALID_SOCKET) {
        closesocket(clientSocket);
        clientSocket = INVALID_SOCKET;
    }
    if (serverSocket != INVALID_SOCKET) {
        closesocket(serverSocket);
        serverSocket = INVALID_SOCKET;
    }
    WSACleanup();
    isConnected = false;
}

bool SocketManager::getConnectionStatus() {
    return isConnected;
}
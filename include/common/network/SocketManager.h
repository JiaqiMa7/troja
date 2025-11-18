#ifndef SOCKET_MANAGER_H
#define SOCKET_MANAGER_H

#pragma comment(lib,"ws2_32.lib")
#include <winsock2.h>
#include <windows.h>

// 前向声明
class CryptoUtils;

#define MASTER_PORT 999
#define BUFFER_SIZE 4096

/**
 * @brief 网络连接管理类
 * 
 * 负责TCP连接的建立、维护、断线重连以及数据的加密传输
 */
class SocketManager {
private:
    SOCKET serverSocket;  // 监听socket
    SOCKET clientSocket;  // 通信socket
    WSADATA wsaData;
    CryptoUtils* crypto;  // 加密工具实例
    bool isConnected;     // 连接状态标记

    /**
     * @brief 初始化Winsock
     * @return 初始化成功返回true，否则返回false
     */
    bool initWinsock();

    /**
     * @brief 绑定与监听端口
     * @return 绑定监听成功返回true，否则返回false
     */
    bool bindAndListen();

public:
    /**
     * @brief 构造函数
     */
    SocketManager();

    /**
     * @brief 析构函数
     */
    ~SocketManager();

    /**
     * @brief 建立服务端连接
     * @return 启动服务成功返回true，否则返回false
     */
    bool startServer();

    /**
     * @brief 发送数据（加密后传输）
     * @param data 要发送的数据
     * @param len 数据长度
     * @return 发送成功返回true，否则返回false
     */
    bool sendData(const char* data, int len);

    /**
     * @brief 接收数据（解密后返回）
     * @param buffer 接收数据缓冲区
     * @param maxLen 缓冲区最大长度
     * @return 实际接收到的数据长度，失败返回负数
     */
    int recvData(char* buffer, int maxLen);

    /**
     * @brief 断线重连
     * @return 重连成功返回true，否则返回false
     */
    bool reconnect();

    /**
     * @brief 关闭连接
     */
    void closeConnection();

    /**
     * @brief 获取连接状态
     * @return 已连接返回true，未连接返回false
     */
    bool getConnectionStatus();
};

#endif // SOCKET_MANAGER_H
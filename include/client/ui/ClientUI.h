#ifndef CLIENT_UI_H
#define CLIENT_UI_H

#include <string>

/**
 * @brief 客户端UI类（概念性实现）
 * 
 * 简易客户端UI，用于连接配置和控制界面
 * 注意：这是一个概念性实现，实际项目中可能需要使用Qt或其他GUI库
 */
class ClientUI {
private:
    std::string serverIP;      // 服务器IP地址
    int serverPort;            // 服务器端口

public:
    /**
     * @brief 构造函数
     */
    ClientUI();

    /**
     * @brief 析构函数
     */
    ~ClientUI();

    /**
     * @brief 显示连接配置界面
     */
    void showConnectDialog();

    /**
     * @brief 显示主控制界面
     */
    void showMainWindow();

    /**
     * @brief 设置服务器IP地址
     * @param ip IP地址
     */
    void setServerIP(const std::string& ip);

    /**
     * @brief 设置服务器端口
     * @param port 端口号
     */
    void setServerPort(int port);

    /**
     * @brief 获取服务器IP地址
     * @return IP地址
     */
    std::string getServerIP() const;

    /**
     * @brief 获取服务器端口
     * @return 端口号
     */
    int getServerPort() const;
};

#endif // CLIENT_UI_H
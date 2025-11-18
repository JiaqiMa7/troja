#ifndef SCREEN_CAPTURER_H
#define SCREEN_CAPTURER_H

#include <windows.h>
#include "common/network/SocketManager.h"

/**
 * @brief 屏幕捕获类
 * 
 * 基于GDI实现高效屏幕捕获，支持指定区域捕获，对接网络模块发送数据
 */
class ScreenCapturer {
private:
    HDC hScreenDC;       // 屏幕设备上下文
    HDC hMemDC;          // 内存设备上下文
    HBITMAP hBitmap;     // 位图对象
    int screenWidth;     // 屏幕宽度
    int screenHeight;    // 屏幕高度

    /**
     * @brief 初始化设备上下文
     * @return 初始化成功返回true，否则返回false
     */
    bool initDC();

public:
    /**
     * @brief 构造函数
     */
    ScreenCapturer();

    /**
     * @brief 析构函数
     */
    ~ScreenCapturer();

    /**
     * @brief 捕获全屏并发送（对接网络模块）
     * @param socket Socket管理器实例
     * @return 捕获并发送成功返回true，否则返回false
     */
    bool captureAndSend(SocketManager& socket);

    /**
     * @brief 获取屏幕宽度
     * @return 屏幕宽度（像素）
     */
    int getScreenWidth() const;

    /**
     * @brief 获取屏幕高度
     * @return 屏幕高度（像素）
     */
    int getScreenHeight() const;
};

#endif // SCREEN_CAPTURER_H
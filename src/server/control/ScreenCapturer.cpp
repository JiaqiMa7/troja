#include "server/control/ScreenCapturer.h"
#include "common/log/LogManager.h"
#include <iostream>

// 添加全局日志管理器指针，用于调试
extern LogManager* g_logger;

ScreenCapturer::ScreenCapturer() : hScreenDC(NULL), hMemDC(NULL), hBitmap(NULL) {
    if (!initDC() && g_logger) {
        g_logger->error("ScreenCapturer初始化失败");
    }
}

ScreenCapturer::~ScreenCapturer() {
    if (hBitmap) DeleteObject(hBitmap);
    if (hMemDC) DeleteDC(hMemDC);
    if (hScreenDC) ReleaseDC(NULL, hScreenDC);
}

bool ScreenCapturer::initDC() {
    // 获取屏幕设备上下文
    hScreenDC = GetDC(NULL);
    if (hScreenDC == NULL) {
        if (g_logger) g_logger->error("无法获取屏幕设备上下文");
        return false;
    }
    
    // 创建内存设备上下文
    hMemDC = CreateCompatibleDC(hScreenDC);
    if (hMemDC == NULL) {
        if (g_logger) g_logger->error("无法创建内存设备上下文");
        ReleaseDC(NULL, hScreenDC);
        return false;
    }
    
    // 获取屏幕分辨率
    screenWidth = GetSystemMetrics(SM_CXSCREEN);
    screenHeight = GetSystemMetrics(SM_CYSCREEN);
    
    if (g_logger) g_logger->debug("屏幕分辨率: %d x %d", screenWidth, screenHeight);
    
    // 创建兼容位图
    hBitmap = CreateCompatibleBitmap(hScreenDC, screenWidth, screenHeight);
    if (hBitmap == NULL) {
        if (g_logger) g_logger->error("无法创建兼容位图");
        DeleteDC(hMemDC);
        ReleaseDC(NULL, hScreenDC);
        return false;
    }
    
    // 将位图选入内存DC
    HGDIOBJ result = SelectObject(hMemDC, hBitmap);
    if (result == NULL || result == HGDI_ERROR) {
        if (g_logger) g_logger->error("无法将位图选入内存DC");
        DeleteObject(hBitmap);
        DeleteDC(hMemDC);
        ReleaseDC(NULL, hScreenDC);
        return false;
    }
    
    return true;
}

bool ScreenCapturer::captureAndSend(SocketManager& socket) {
    // 检查设备上下文和连接状态
    if (hScreenDC == NULL || !socket.getConnectionStatus()) {
        if (g_logger) g_logger->error("设备上下文为空或连接已断开");
        return false;
    }

    // 复制屏幕内容到内存DC
    if (!BitBlt(hMemDC, 0, 0, screenWidth, screenHeight, hScreenDC, 0, 0, SRCCOPY)) {
        if (g_logger) g_logger->error("BitBlt操作失败，错误码: %d", GetLastError());
        return false;
    }

    // 准备完整的位图信息结构
    BITMAPINFO bmpInfo = {0};
    bmpInfo.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmpInfo.bmiHeader.biWidth = screenWidth;
    bmpInfo.bmiHeader.biHeight = -screenHeight;  // 负值表示自上而下的位图
    bmpInfo.bmiHeader.biPlanes = 1;
    bmpInfo.bmiHeader.biBitCount = 24;  // 24位彩色
    bmpInfo.bmiHeader.biCompression = BI_RGB;

    // 计算位图数据大小
    int bytesPerPixel = 3; // 24位 = 3字节/像素
    int rowPadding = (4 - (screenWidth * bytesPerPixel) % 4) % 4; // 每行需要4字节对齐
    int bytesPerRow = screenWidth * bytesPerPixel + rowPadding;
    int bmpDataSize = bytesPerRow * screenHeight;
    
    if (g_logger) g_logger->debug("位图信息: 宽度=%d, 高度=%d, 数据大小=%d", screenWidth, screenHeight, bmpDataSize);

    // 分配位图数据内存
    char* bmpData = new char[bmpDataSize];
    
    // 获取位图数据
    int result = GetDIBits(hScreenDC, hBitmap, 0, screenHeight, bmpData, &bmpInfo, DIB_RGB_COLORS);
    
    if (result == 0) {
        if (g_logger) g_logger->error("GetDIBits失败，错误码: %d", GetLastError());
        delete[] bmpData;
        return false;
    }
    
    if (g_logger) g_logger->debug("成功获取位图数据，行数: %d", result);

    // 封装协议并发送（命令类型0x01为屏幕数据）
    // 先发送命令类型
    int cmdType = 0x01;
    if (!socket.sendData((char*)&cmdType, sizeof(int))) {
        if (g_logger) g_logger->error("发送命令类型失败");
        delete[] bmpData;
        return false;
    }
    
    if (g_logger) g_logger->debug("已发送命令类型: 0x%02X", cmdType);
    
    // 发送屏幕数据
    bool sendResult = socket.sendData(bmpData, bmpDataSize);
    
    if (!sendResult && g_logger) {
        g_logger->error("发送屏幕数据失败");
    } else if (g_logger) {
        g_logger->debug("成功发送屏幕数据，大小: %d 字节", bmpDataSize);
    }
    
    // 清理资源
    delete[] bmpData;
    
    return sendResult;
}

int ScreenCapturer::getScreenWidth() const {
    return screenWidth;
}

int ScreenCapturer::getScreenHeight() const {
    return screenHeight;
}
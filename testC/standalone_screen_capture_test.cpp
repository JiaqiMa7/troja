#include <windows.h>
#include "common/log/LogManager.h"
#include <iostream>
#include <fstream>

/**
 * @brief 独立屏幕捕获测试程序
 * 
 * 用于独立测试屏幕捕获功能，不依赖其他模块
 */

// 全局日志管理器指针
LogManager* g_logger = nullptr;

class StandaloneScreenCapturer {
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
    bool initDC() {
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

public:
    /**
     * @brief 构造函数
     */
    StandaloneScreenCapturer() : hScreenDC(NULL), hMemDC(NULL), hBitmap(NULL) {
        if (!initDC() && g_logger) {
            g_logger->error("ScreenCapturer初始化失败");
        }
    }

    /**
     * @brief 析构函数
     */
    ~StandaloneScreenCapturer() {
        if (hBitmap) DeleteObject(hBitmap);
        if (hMemDC) DeleteDC(hMemDC);
        if (hScreenDC) ReleaseDC(NULL, hScreenDC);
    }

    /**
     * @brief 捕获屏幕到BMP文件
     * @param filename 保存的文件名
     * @return 捕获成功返回true，否则返回false
     */
    bool captureToBMP(const char* filename) {
        // 检查设备上下文
        if (hScreenDC == NULL) {
            if (g_logger) g_logger->error("设备上下文为空");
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
        
        // 创建BMP文件
        std::ofstream file(filename, std::ios::binary);
        if (!file.is_open()) {
            if (g_logger) g_logger->error("无法创建文件: %s", filename);
            delete[] bmpData;
            return false;
        }
        
        // 写入BMP文件头
        BITMAPFILEHEADER fileHeader = {0};
        fileHeader.bfType = 0x4D42; // "BM"
        fileHeader.bfSize = sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER) + bmpDataSize;
        fileHeader.bfOffBits = sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER);
        
        file.write((char*)&fileHeader, sizeof(BITMAPFILEHEADER));
        file.write((char*)&bmpInfo.bmiHeader, sizeof(BITMAPINFOHEADER));
        file.write(bmpData, bmpDataSize);
        
        file.close();
        
        if (g_logger) g_logger->info("屏幕截图已保存到: %s", filename);
        
        // 清理资源
        delete[] bmpData;
        
        return true;
    }

    /**
     * @brief 获取屏幕宽度
     * @return 屏幕宽度（像素）
     */
    int getScreenWidth() const {
        return screenWidth;
    }

    /**
     * @brief 获取屏幕高度
     * @return 屏幕高度（像素）
     */
    int getScreenHeight() const {
        return screenHeight;
    }
};

int main() {
    LogManager logger("standalone_screen_capture_test.log", LogManager::LOG_DEBUG);
    g_logger = &logger;
    
    logger.info("开始独立屏幕捕获测试");
    
    // 创建屏幕捕获器
    StandaloneScreenCapturer capturer;
    
    logger.info("屏幕分辨率: %d x %d", capturer.getScreenWidth(), capturer.getScreenHeight());
    
    if (capturer.getScreenWidth() > 0 && capturer.getScreenHeight() > 0) {
        logger.info("屏幕捕获器初始化成功");
        
        // 尝试捕获屏幕并保存为BMP文件
        if (capturer.captureToBMP("screenshot.bmp")) {
            logger.info("屏幕截图成功保存");
        } else {
            logger.error("屏幕截图保存失败");
        }
        
        return 0;
    } else {
        logger.error("屏幕捕获器初始化失败");
        return -1;
    }
}
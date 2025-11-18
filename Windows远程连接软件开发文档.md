# Windows远程连接软件开发文档（小组分工版）

# 一、项目概述

## 1.1 项目目标

开发一款基于C++的Windows远程连接软件，实现远程主机的连接管理、系统控制（含基础代码中的自启动与Telnet功能）、屏幕捕获与输入模拟核心能力，要求模块化设计、代码可复用，且必须集成给定的基础代码功能。

## 1.2 核心功能清单

- 网络通信：TCP连接建立、断线重连、数据加密传输

- 系统集成：注册表自启动、启动文件夹复制（复用基础代码）

- 远程控制：屏幕实时捕获、鼠标/键盘输入模拟

- 服务管理：服务器端Windows服务安装/卸载/启停

- 基础交互：Telnet命令交互（复用基础代码Socket逻辑）

# 二、小组分工明细

|组员角色|负责模块|核心职责|交付物|技术栈|
|---|---|---|---|---|
|组员A（网络核心）|网络通信模块+ 数据加密模块|1. 基础代码Socket逻辑改造与封装2. 连接管理（建立/断线重连/关闭）3. 通信协议设计与实现4. 数据加密（传输内容加密）|1. 网络模块源码（.h/.cpp）2. 加密工具类源码3. 通信协议文档4. 单元测试用例|Winsock2、OpenSSL、TCP协议|
|组员B（系统集成）|系统集成模块+ 服务管理模块|1. 基础代码自启动功能复用与优化2. Windows服务安装/卸载/启停实现3. 系统信息获取（主机名、IP等）4. 日志管理（操作日志记录）|1. 系统工具类源码2. 服务管理源码3. 日志模块源码4. 服务安装脚本（.bat）|Windows API、注册表操作、服务控制管理器|
|组员C（远程控制）|远程控制核心模块+ 客户端UI（简易）|1. 屏幕捕获功能实现2. 鼠标/键盘输入模拟3. 基础Telnet交互对接（复用Socket）4. 客户端简易UI（连接配置、控制界面）|1. 屏幕捕获源码2. 输入模拟源码3. 客户端UI源码4. 控制逻辑测试报告|GDI/DXGI、Windows输入API、Qt（UI可选）|
# 三、各模块实现规范（含基础代码嵌入）

## 3.1 通用规范

- 编码风格：采用驼峰命名法，类名首字母大写（如SocketManager），函数名首字母小写（如initSocket），常量全大写（如MAX_BUFFER_SIZE）

- 文件结构：每个类对应独立的.h和.cpp文件，头文件需加防重复包含宏（#ifndef XXX_H_XXX）

- 错误处理：所有API调用需判断返回值，通过日志记录错误信息，禁止直接忽略错误

- 依赖管理：第三方库（如OpenSSL、Qt）统一放在项目third_party目录，通过相对路径引用

## 3.2 组员A：网络通信与加密模块

### 3.2.1 模块结构

核心类：SocketManager（网络连接管理）、PacketParser（协议解析）、CryptoUtils（加密工具）

### 3.2.2 基础代码嵌入与改造

核心改造基础代码中的`open_telnet()`函数，提取Socket核心逻辑并封装，保留Winsock初始化、绑定监听等核心代码，扩展断线重连与加密能力。

#### 示例：SocketManager类（核心代码）

```cpp

#pragma comment(lib,"ws2_32.lib")
#include <winsock2.h>
#include <windows.h>
#include "CryptoUtils.h"

#define MASTER_PORT 999
#define BUFFER_SIZE 4096

class SocketManager {
private:
    SOCKET serverSocket;  // 监听socket
    SOCKET clientSocket;  // 通信socket
    WSADATA wsaData;
    CryptoUtils crypto;   // 加密工具实例
    bool isConnected;     // 连接状态标记

    // 初始化Winsock（复用基础代码逻辑）
    bool initWinsock() {
        ZeroMemory(&wsaData, sizeof(WSADATA));
        if (WSAStartup(0x202, &wsaData) != 0) {
            // 调用日志模块记录错误
            return false;
        }
        return true;
    }

    // 绑定与监听（复用基础代码逻辑）
    bool bindAndListen() {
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

public:
    SocketManager() : isConnected(false), serverSocket(INVALID_SOCKET), clientSocket(INVALID_SOCKET) {}
    ~SocketManager() { closeConnection(); }

    // 建立服务端连接
    bool startServer() {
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

    // 发送数据（加密后传输）
    bool sendData(const char* data, int len) {
        if (!isConnected) return false;
        // 加密数据
        char encryptedData[BUFFER_SIZE];
        int encryptLen = crypto.aesEncrypt(data, len, encryptedData, BUFFER_SIZE);
        if (encryptLen <= 0) return false;
        // 发送数据（先发送长度，再发送内容）
        send(clientSocket, (char*)&encryptLen, sizeof(int), 0);
        return send(clientSocket, encryptedData, encryptLen, 0) != SOCKET_ERROR;
    }

    // 接收数据（解密后返回）
    int recvData(char* buffer, int maxLen) {
        if (!isConnected) return -1;
        int len = 0;
        // 先接收加密数据长度
        if (recv(clientSocket, (char*)&len, sizeof(int), 0) <= 0) return -1;
        if (len > maxLen) return -2;
        // 接收加密数据并解密
        char encryptedData[BUFFER_SIZE];
        if (recv(clientSocket, encryptedData, len, 0) <= 0) return -1;
        return crypto.aesDecrypt(encryptedData, len, buffer, maxLen);
    }

    // 断线重连（新增功能）
    bool reconnect() {
        closeConnection();
        return startServer();
    }

    // 关闭连接（复用基础代码收尾逻辑）
    void closeConnection() {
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

    bool getConnectionStatus() { return isConnected; }
};

```

### 3.2.3 通信协议设计

采用“头部+数据”格式，确保数据传输完整性：

- 头部（8字节）：4字节数据长度 + 4字节命令类型（如0x01=屏幕数据，0x02=输入指令，0x03=Telnet命令）

- 数据区：加密后的实际内容（屏幕像素数据、输入坐标、命令字符串等）

## 3.3 组员B：系统集成与服务管理模块

### 3.3.1 模块结构

核心类：SystemService（服务管理）、AutoStartUtils（自启动管理）、LogManager（日志管理）

### 3.3.2 基础代码嵌入与优化

完全复用基础代码中的`regedit()`、`autopen()`及自启动文件夹复制逻辑，封装为工具类，优化错误处理与路径兼容性（如适配Win10/11路径）。

#### 示例：AutoStartUtils类（核心代码）

```cpp

#include <windows.h>
#include <shlobj.h>
#include "LogManager.h"

class AutoStartUtils {
private:
    LogManager& log;  // 日志实例（单例引用）

    // 获取启动文件夹路径（适配不同Windows版本）
    bool getStartupPath(char* path, int maxLen) {
        // 调用SHGetFolderPath获取公共启动文件夹
        if (SHGetFolderPathA(NULL, CSIDL_COMMON_STARTUP, NULL, 0, path) != S_OK) {
            log.error("获取启动文件夹失败");
            return false;
        }
        strcat_s(path, maxLen, "\\svghost.exe");
        return true;
    }

public:
    AutoStartUtils(LogManager& logInst) : log(logInst) {}

    // 复制程序到启动文件夹（复用基础代码逻辑）
    bool copyToStartup() {
        char selfPath[MAX_PATH] = {0};
        char startupPath[MAX_PATH] = {0};

        // 获取自身路径
        if (GetModuleFileNameA(NULL, selfPath, MAX_PATH) == 0) {
            log.error("获取程序路径失败");
            return false;
        }
        // 获取启动文件夹路径
        if (!getStartupPath(startupPath, MAX_PATH)) {
            return false;
        }
        // 复制文件（覆盖已存在文件）
        if (!CopyFileA(selfPath, startupPath, FALSE)) {
            log.error("复制到启动文件夹失败，错误码：%d", GetLastError());
            return false;
        }
        log.info("程序已复制到启动文件夹：%s", startupPath);
        return true;
    }

    // 注册表自启动（复用基础代码逻辑）
    bool setRegAutoStart(const char* keyName, const char* exePath) {
        char regPath[] = "Software\\Microsoft\\Windows\\CurrentVersion\\Run";
        HKEY hKey;
        // 打开注册表项
        LONG ret = RegOpenKeyExA(HKEY_LOCAL_MACHINE, regPath, 0, KEY_ALL_ACCESS, &hKey);
        if (ret != ERROR_SUCCESS) {
            log.error("打开注册表失败，错误码：%d", ret);
            return false;
        }
        // 设置注册表值
        ret = RegSetValueExA(hKey, keyName, 0, REG_EXPAND_SZ, (BYTE*)exePath, strlen(exePath) + 1);
        if (ret != ERROR_SUCCESS) {
            log.error("设置注册表失败，错误码：%d", ret);
            RegCloseKey(hKey);
            return false;
        }
        RegCloseKey(hKey);
        log.info("注册表自启动已配置，键名：%s", keyName);
        return true;
    }

    // 移除注册表自启动
    bool removeRegAutoStart(const char* keyName) {
        char regPath[] = "Software\\Microsoft\\Windows\\CurrentVersion\\Run";
        HKEY hKey;
        LONG ret = RegOpenKeyExA(HKEY_LOCAL_MACHINE, regPath, 0, KEY_ALL_ACCESS, &hKey);
        if (ret != ERROR_SUCCESS) {
            log.error("打开注册表失败，错误码：%d", ret);
            return false;
        }
        ret = RegDeleteValueA(hKey, keyName);
        RegCloseKey(hKey);
        if (ret != ERROR_SUCCESS) {
            log.error("删除注册表项失败，错误码：%d", ret);
            return false;
        }
        log.info("已移除注册表自启动项：%s", keyName);
        return true;
    }
};

```

### 3.3.3 服务管理核心逻辑

通过Windows服务控制管理器（SCM）实现服务的安装、启动、停止，核心函数包括：

- installService()：创建服务注册表项，关联可执行程序

- startService()：通过SCM启动服务

- stopService()：发送停止命令给服务进程

- serviceMain()：服务入口函数，启动后调用Socket模块监听连接

## 3.4 组员C：远程控制核心模块

### 3.4.1 模块结构

核心类：ScreenCapturer（屏幕捕获）、InputSimulator（输入模拟）、RemoteController（控制逻辑整合）、ClientUI（简易客户端）

### 3.4.2 屏幕捕获实现

基于GDI实现高效屏幕捕获，支持指定区域捕获，对接网络模块发送数据：

```cpp

#include <windows.h>
#include "SocketManager.h"

class ScreenCapturer {
private:
    HDC hScreenDC;       // 屏幕设备上下文
    HDC hMemDC;          // 内存设备上下文
    HBITMAP hBitmap;     // 位图对象
    int screenWidth;     // 屏幕宽度
    int screenHeight;    // 屏幕高度

    // 初始化设备上下文
    bool initDC() {
        hScreenDC = GetDC(NULL);
        if (hScreenDC == NULL) return false;
        hMemDC = CreateCompatibleDC(hScreenDC);
        if (hMemDC == NULL) {
            ReleaseDC(NULL, hScreenDC);
            return false;
        }
        // 获取屏幕分辨率
        screenWidth = GetSystemMetrics(SM_CXSCREEN);
        screenHeight = GetSystemMetrics(SM_CYSCREEN);
        // 创建兼容位图
        hBitmap = CreateCompatibleBitmap(hScreenDC, screenWidth, screenHeight);
        SelectObject(hMemDC, hBitmap);
        return true;
    }

public:
    ScreenCapturer() : hScreenDC(NULL), hMemDC(NULL), hBitmap(NULL) {
        initDC();
    }

    ~ScreenCapturer() {
        if (hBitmap) DeleteObject(hBitmap);
        if (hMemDC) DeleteDC(hMemDC);
        if (hScreenDC) ReleaseDC(NULL, hScreenDC);
    }

    // 捕获全屏并发送（对接网络模块）
    bool captureAndSend(SocketManager& socket) {
        if (hScreenDC == NULL || !socket.getConnectionStatus()) return false;

        // 复制屏幕内容到内存DC
        BitBlt(hMemDC, 0, 0, screenWidth, screenHeight, hScreenDC, 0, 0, SRCCOPY);

        // 提取位图数据（简化，实际需处理像素格式）
        BITMAPINFOHEADER bmpHeader = {0};
        bmpHeader.biSize = sizeof(BITMAPINFOHEADER);
        bmpHeader.biWidth = screenWidth;
        bmpHeader.biHeight = -screenHeight;  // 正方向
        bmpHeader.biPlanes = 1;
        bmpHeader.biBitCount = 24;  // 24位彩色
        bmpHeader.biCompression = BI_RGB;

        char* bmpData = new char[screenWidth * screenHeight * 3];
        GetDIBits(hMemDC, hBitmap, 0, screenHeight, bmpData, (BITMAPINFO*)&bmpHeader, DIB_RGB_COLORS);

        // 封装协议并发送（命令类型0x01为屏幕数据）
        int cmdType = 0x01;
        socket.sendData((char*)&cmdType, sizeof(int));
        socket.sendData(bmpData, screenWidth * screenHeight * 3);

        delete[] bmpData;
        return true;
    }

    int getScreenWidth() { return screenWidth; }
    int getScreenHeight() { return screenHeight; }
};

```

### 3.4.3 输入模拟与Telnet对接

- 输入模拟：通过SendInput()函数模拟鼠标移动、点击和键盘输入，接收客户端传输的坐标/按键数据后调用

- Telnet对接：复用组员A的SocketManager类，接收客户端发送的Telnet命令（命令类型0x03），调用CreateProcess()启动cmd并绑定输入输出流（复用基础代码核心逻辑）

### 3.4.4 远程控制器实现

整合屏幕捕获、输入模拟和网络通信功能，实现完整的远程控制逻辑：

```cpp

class RemoteController {
private:
    ScreenCapturer screenCapturer;      // 屏幕捕获器
    InputSimulator inputSimulator;      // 输入模拟器
    SocketManager* socketManager;       // Socket管理器
    LogManager* logger;                 // 日志管理器
    std::atomic<bool> isRunning;        // 运行状态标记
    std::thread captureThread;          // 屏幕捕获线程
    int captureInterval;                // 屏幕捕获间隔（毫秒）

public:
    RemoteController(SocketManager* socketMgr, LogManager* logMgr);
    ~RemoteController();
    
    bool start();                       // 启动远程控制服务
    void stop();                        // 停止远程控制服务
    void setCaptureInterval(int interval); // 设置屏幕捕获间隔
    bool processNetworkData();          // 处理网络数据
};

```


# 四、模块交互流程

## 4.1 服务端启动流程

1. SystemService启动：安装并启动Windows服务

2. AutoStartUtils执行：复制程序到启动文件夹+配置注册表自启动

3. SocketManager初始化：启动监听，等待客户端连接

4. RemoteController初始化：启动屏幕捕获线程与输入监听线程

## 4.2 远程控制流程

1. 客户端通过UI输入服务端IP，调用SocketManager建立连接

2. 服务端接收连接后，ScreenCapturer开始捕获屏幕并发送数据

3. 客户端接收屏幕数据，通过ClientUI渲染显示

4. 客户端发送鼠标/键盘指令，服务端InputSimulator执行对应操作

5. 客户端发送Telnet命令，服务端通过Socket转发至cmd并返回结果

# 五、编译与部署规范

## 5.1 编译环境

- 编译器：Visual Studio 2019/2022（MSVC）

- 平台工具集：v142或更高

- 目标平台：x86/x64（统一为x64）

## 5.2 编译配置

使用CMake统一管理编译，根目录CMakeLists.txt需包含各模块源码，示例：

```cmake

cmake_minimum_required(VERSION 3.15)
project(RemoteControl)

set(CMAKE_CXX_STANDARD 11)
set(OUTPUT_DIR ${CMAKE_SOURCE_DIR}/bin)

# 公共模块
add_library(common STATIC
    src/common/network/SocketManager.cpp
    src/common/crypto/CryptoUtils.cpp
    src/common/system/AutoStartUtils.cpp
    src/common/log/LogManager.cpp
)

# 服务端
add_executable(RemoteServer
    src/server/main_server.cpp
    src/server/service/SystemService.cpp
    src/server/control/ScreenCapturer.cpp
    src/server/control/InputSimulator.cpp
)

# 客户端
add_executable(RemoteClient
    src/client/main_client.cpp
    src/client/ui/ConnectDialog.cpp
    src/client/ui/MainWindow.cpp
)

# 链接依赖库
target_link_libraries(RemoteServer common ws2_32.lib crypt32.lib advapi32.lib)
target_link_libraries(RemoteClient common ws2_32.lib crypt32.lib Qt5Widgets.lib)

# 设置输出目录
set_target_properties(RemoteServer RemoteClient PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${OUTPUT_DIR}
)

```

## 5.3 部署步骤

1. 服务端部署：
        运行scripts/install_service.bat安装服务（管理员权限）

2. 通过服务管理器启动“RemoteControlService”服务

3. 客户端部署：
        将bin/RemoteClient.exe与Qt依赖库（如Qt5Widgets.dll）放在同一目录

4. 双击运行，输入服务端IP和端口（默认999）建立连接

# 六、协作与版本控制规范

## 6.1 代码提交规范

提交信息格式：[模块名] 操作内容（如[网络模块] 修复断线重连bug）

- 新增功能：[模块名] 新增XX功能（如[系统模块] 新增日志滚动功能）

- bug修复：[模块名] 修复XX问题（如[控制模块] 修复屏幕捕获黑屏问题）

- 代码优化：[模块名] 优化XX逻辑（如[网络模块] 优化数据加密效率）

## 6.2 分支管理

- main：主分支，仅合并测试通过的代码

- dev：开发分支，各模块开发完成后合并至此

- feature/模块名：功能分支，各组员在对应分支开发（如feature/network）

## 6.3 沟通与同步

- 每日同步：通过小组会议同步开发进度，反馈问题

- 接口确认：模块间接口（如Socket的sendData函数）确定后写入文档，不可擅自修改

- 测试协同：模块开发完成后，提供单元测试用例，由其他组员协助交叉测试

# 七、附录：基础代码完整复用位置

|基础代码函数|复用模块|所在文件|改造说明|
|---|---|---|---|
|open_telnet()|网络模块|SocketManager.cpp|提取Socket初始化、绑定、监听核心逻辑，封装为startServer()方法，扩展断线重连与加密|
|regedit()/autopen()|系统模块|AutoStartUtils.cpp|封装为setRegAutoStart()方法，优化错误处理与路径兼容性|
|main()中自启动逻辑|系统模块|SystemService.cpp|迁移至服务启动入口，在服务初始化时执行自启动配置|
|CreateProcess()启动cmd|控制模块|RemoteController.cpp|保留cmd启动与流绑定逻辑，对接Socket接收命令并返回结果|
> （注：文档部分内容可能由 AI 生成）
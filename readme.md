# Windows远程连接软件

这是一个基于C++的Windows远程连接软件，实现了远程主机的连接管理、系统控制、屏幕捕获与输入模拟等功能。

## 测试程序说明

项目包含多个测试程序，用于验证各个模块的功能。所有测试程序位于`testA`目录下，使用时请将编译好的可执行文件复制到该目录运行。

### 1. test_common.exe
- **功能**: 综合测试程序，测试所有公共模块（日志、加密、工具类、协议解析、网络）
- **使用方法**: 直接运行，观察输出结果
- **预期结果**: 所有模块测试通过，生成test.log日志文件

### 2. log_test.exe
- **功能**: 专门测试日志模块功能
- **使用方法**: 直接运行，观察输出结果
- **预期结果**: 显示日志记录过程，生成log_test.log日志文件

### 3. crypto_test.exe
- **功能**: 专门测试加密模块功能
- **使用方法**: 直接运行，观察输出结果
- **预期结果**: 显示加密和解密过程，验证加解密结果正确性

### 4. network_test.exe
- **功能**: 基础网络模块测试
- **使用方法**: 直接运行，使用telnet连接localhost:999端口进行测试
- **预期结果**: 服务器启动成功并等待客户端连接

### 5. detailed_network_test.exe
- **功能**: 详细网络模块测试
- **使用方法**: 直接运行，使用telnet连接localhost:999端口进行测试
- **预期结果**: 测试网络连接、数据发送接收、断线重连等功能

### 6. test_common_fixed.exe
- **功能**: 修复了控制台输出编码问题的综合测试程序
- **使用方法**: 直接运行，观察输出结果
- **预期结果**: 所有模块测试通过，无乱码显示

### 7. system_test.exe
- **功能**: 系统模块测试程序，测试自启动、系统信息获取、服务管理等功能
- **使用方法**: 直接运行，观察输出结果
- **预期结果**: 显示系统信息获取结果，测试自启动功能
- **位置**: 位于`testB`目录下
- **管理员权限**: 部分功能（自启动、服务管理）需要管理员权限才能正常工作

### 8. service_test.exe
- **功能**: 服务管理功能专项测试程序
- **使用方法**: 以管理员权限运行，观察输出结果
- **预期结果**: 成功安装、启动、停止和卸载Windows服务
- **位置**: 位于`testB`目录下
- **管理员权限**: 必须以管理员权限运行

### 9. screen_capture_test.exe
- **功能**: 屏幕捕获功能测试程序
- **使用方法**: 直接运行，使用telnet连接localhost:999端口进行测试
- **预期结果**: 成功捕获屏幕并发送数据到客户端
- **位置**: 位于`testC`目录下

### 10. input_simulator_test.exe
- **功能**: 输入模拟功能测试程序
- **使用方法**: 直接运行，观察鼠标和键盘操作
- **预期结果**: 鼠标移动、点击和键盘输入操作正常执行
- **位置**: 位于`testC`目录下

### 11. remote_controller_test.exe
- **功能**: 远程控制器功能测试程序
- **使用方法**: 直接运行，使用客户端连接localhost:999端口进行测试
- **预期结果**: 成功处理屏幕捕获、输入模拟和网络通信
- **位置**: 位于`testC`目录下

## 项目结构

- `include/common/` - 公共基础模块头文件
- `src/common/` - 公共基础模块源文件
- `testA/` - 组员A测试程序目录
- `testB/` - 组员B测试程序目录
- `testC/` - 组员C测试程序目录
- `third_party/` - 第三方库
- `scripts/` - 脚本文件
- `bin/` - 编译输出目录
- `include/server/control/` - 组员C远程控制模块头文件
- `src/server/control/` - 组员C远程控制模块源文件
- `include/client/ui/` - 组员C客户端UI模块头文件
- `src/client/ui/` - 组员C客户端UI模块源文件

## 模块分工

- 组员A：公共基础模块（网络通信、加密认证、日志系统、通用工具类）
- 组员B：系统集成模块（自启动管理、服务管理、系统信息获取）
- 组员C：客户端模块

## 协作规范

- 代码提交格式：[模块名] 操作内容
- 分支管理：
  - main：主分支，仅合并测试通过的代码
  - dev：开发分支
  - feature/模块名：功能分支

## 构建说明

### 构建环境要求
- CMake 3.15或更高版本
- Visual Studio 2019/2022 (MSVC)
- Windows SDK

### 构建步骤
```bash
# 创建构建目录
mkdir build
cd build

# 生成构建文件
cmake ..

# 编译项目
cmake --build .

# 编译后的静态库将位于bin/目录下
```

## 模块接口说明

### 1. 网络通信模块

#### 1.1 SocketManager类

位于：`include/common/network/SocketManager.h`

##### 构造与析构
- `SocketManager()` - 构造函数，初始化网络连接状态
- `~SocketManager()` - 析构函数，释放资源

##### 主要功能函数
- `bool startServer()` - 建立服务端连接，监听客户端连接请求
- `bool sendData(const char* data, int len)` - 发送数据（自动加密）
- `int recvData(char* buffer, int maxLen)` - 接收数据（自动解密）
- `bool reconnect()` - 断线重连
- `void closeConnection()` - 关闭连接
- `bool getConnectionStatus()` - 获取连接状态

##### 使用示例
``cpp
#include "common/network/SocketManager.h"

SocketManager socketMgr;
if (socketMgr.startServer()) {
    // 发送数据
    const char* msg = "Hello World";
    socketMgr.sendData(msg, strlen(msg));
    
    // 接收数据
    char buffer[4096];
    int len = socketMgr.recvData(buffer, sizeof(buffer));
    if (len > 0) {
        // 处理接收到的数据
    }
}
```

#### 1.2 PacketParser类

位于：`include/common/network/PacketParser.h`

##### 构造与析构
- `PacketParser()` - 构造函数
- `~PacketParser()` - 析构函数

##### 主要功能函数
- `bool parseHeader(const char* headerData)` - 解析数据包头部
- `int packHeader(char* buffer, int dataLen, int cmdType)` - 封装数据包头部
- `int getDataLength() const` - 获取数据长度
- `int getCommandType() const` - 获取命令类型
- `void setDataLength(int len)` - 设置数据长度
- `void setCommandType(int type)` - 设置命令类型

##### 协议格式
- 头部：8字节（4字节数据长度 + 4字节命令类型）
- 数据区：实际数据内容

##### 使用示例
``cpp
#include "common/network/PacketParser.h"

PacketParser parser;
char header[8] = {0};
// 假设已从网络接收到头部数据
if (parser.parseHeader(header)) {
    int dataLen = parser.getDataLength();
    int cmdType = parser.getCommandType();
    // 根据数据长度和命令类型处理后续数据
}
```

### 2. 加密模块

#### 2.1 CryptoUtils类

位于：`include/common/crypto/CryptoUtils.h`

##### 构造与析构
- `CryptoUtils()` - 构造函数，初始化默认密钥
- `~CryptoUtils()` - 析构函数

##### 主要功能函数
- `int aesEncrypt(const char* input, int inputLen, char* output, int maxOutputLen)` - AES加密
- `int aesDecrypt(const char* input, int inputLen, char* output, int maxOutputLen)` - AES解密
- `bool setAesKey(const unsigned char* key, int keyLen)` - 设置AES密钥

##### 使用示例
```
#include "common/crypto/CryptoUtils.h"

CryptoUtils crypto;
const char* plaintext = "This is a secret message";
char ciphertext[256];
char decrypted[256];

// 加密
int encryptedLen = crypto.aesEncrypt(plaintext, strlen(plaintext), ciphertext, sizeof(ciphertext));

// 解密
int decryptedLen = crypto.aesDecrypt(ciphertext, encryptedLen, decrypted, sizeof(decrypted));

// 注意：在实际使用中，应使用更强的加密算法和密钥管理机制
```

### 3. 日志模块

#### 3.1 LogManager类

位于：`include/common/log/LogManager.h`

##### 构造与析构
- `LogManager(const std::string& filename = "application.log", LogLevel level = INFO)` - 构造函数
- `~LogManager()` - 析构函数

##### 日志级别
```cpp
enum LogLevel {
    DEBUG = 0,    // 调试信息
    INFO = 1,     // 一般信息
    WARNING = 2,  // 警告信息
    ERROR = 3     // 错误信息
};
```

##### 主要功能函数
- `void debug(const char* format, ...)` - 记录调试日志
- `void info(const char* format, ...)` - 记录信息日志
- `void warning(const char* format, ...)` - 记录警告日志
- `void error(const char* format, ...)` - 记录错误日志
- `void setLogLevel(LogLevel level)` - 设置日志级别
- `void setLogFileName(const std::string& filename)` - 设置日志文件名

##### 使用示例
```
#include "common/log/LogManager.h"

// 创建日志管理器实例
LogManager logger("server.log", LogManager::DEBUG);

// 记录不同级别的日志
logger.debug("这是一个调试信息：%d", 123);
logger.info("服务器已启动，监听端口：%d", 999);
logger.warning("磁盘空间不足，剩余：%d MB", 100);
logger.error("连接失败，错误码：%d", 1001);

// 更改日志级别
logger.setLogLevel(LogManager::ERROR);  // 只记录ERROR级别的日志
```

### 4. 通用工具模块

#### 4.1 Utils类

位于：`include/common/utils/Utils.h`

##### 构造与析构
- `Utils()` - 构造函数
- `~Utils()` - 析构函数

##### 主要功能函数
- `static std::vector<std::string> split(const std::string& str, const std::string& delimiter)` - 字符串分割
- `static std::string trim(const std::string& str)` - 去除字符串两端空白字符
- `static std::string toUpperCase(const std::string& str)` - 字符串转大写
- `static std::string toLowerCase(const std::string& str)` - 字符串转小写
- `static bool fileExists(const std::string& filename)` - 检查文件是否存在
- `static long getFileSize(const std::string& filename)` - 获取文件大小

##### 使用示例
```
#include "common/utils/Utils.h"

// 字符串分割
std::string str = "a,b,c,d";
std::vector<std::string> tokens = Utils::split(str, ",");
// 结果: tokens = {"a", "b", "c", "d"}

// 字符串处理
std::string text = "  Hello World  ";
std::string trimmed = Utils::trim(text);        // "Hello World"
std::string upper = Utils::toUpperCase(text);   // "  HELLO WORLD  "
std::string lower = Utils::toLowerCase(text);   // "  hello world  "

// 文件操作
bool exists = Utils::fileExists("config.txt");
long size = Utils::getFileSize("config.txt");
```

### 5. 系统集成模块

#### 5.1 AutoStartUtils类

位于：`include/common/system/AutoStartUtils.h`

##### 构造与析构
- `AutoStartUtils(LogManager& logInst)` - 构造函数，需要传入日志管理器实例
- `~AutoStartUtils()` - 析构函数

##### 主要功能函数
- `bool copyToStartup()` - 复制程序到启动文件夹实现自启动
- `bool setRegAutoStart(const char* keyName, const char* exePath)` - 设置注册表自启动项
- `bool removeRegAutoStart(const char* keyName)` - 移除注册表自启动项

##### 使用示例
```
#include "common/system/AutoStartUtils.h"
#include "common/log/LogManager.h"

// 创建日志管理器实例
LogManager logger("system.log", LogManager::DEBUG);

// 创建自启动工具实例
AutoStartUtils autoStart(logger);

// 复制程序到启动文件夹
if (autoStart.copyToStartup()) {
    logger.info("设置启动文件夹自启动成功");
} else {
    logger.error("设置启动文件夹自启动失败");
}

// 设置注册表自启动
char selfPath[MAX_PATH];
GetModuleFileNameA(NULL, selfPath, MAX_PATH);
if (autoStart.setRegAutoStart("RemoteControlService", selfPath)) {
    logger.info("设置注册表自启动成功");
} else {
    logger.error("设置注册表自启动失败");
}
```

#### 5.2 SystemService类

位于：`include/common/system/SystemService.h`

##### 构造与析构
- `SystemService(LogManager& logInst)` - 构造函数，需要传入日志管理器实例
- `~SystemService()` - 析构函数

##### 主要功能函数
- `bool startService(const wchar_t* serviceName)` - 启动服务
- `bool stopService(const wchar_t* serviceName)` - 停止服务
- `bool isServiceInstalled(const wchar_t* serviceName)` - 检查服务是否已安装
- `DWORD getServiceStatus(const wchar_t* serviceName)` - 获取服务状态
- `bool install(const wchar_t* serviceName, const wchar_t* displayName)` - 安装Windows服务
- `bool uninstall(const wchar_t* serviceName)` - 卸载Windows服务
- `void serviceMain(DWORD argc, LPWSTR* argv)` - 服务主函数
- `void serviceCtrlHandler(DWORD ctrlCode)` - 服务控制处理函数

##### 使用示例
```
#include "common/system/SystemService.h"
#include "common/log/LogManager.h"

// 创建日志管理器实例
LogManager logger("service.log", LogManager::DEBUG);

// 创建服务管理器实例
SystemService serviceManager(logger);

// 安装服务
if (serviceManager.install(L"RemoteControlService", L"Windows远程控制服务")) {
    logger.info("服务安装成功");
} else {
    logger.error("服务安装失败");
}

// 启动服务
if (serviceManager.startService(L"RemoteControlService")) {
    logger.info("服务启动成功");
} else {
    logger.error("服务启动失败");
}

// 检查服务状态
DWORD status = serviceManager.getServiceStatus(L"RemoteControlService");
if (status == SERVICE_RUNNING) {
    logger.info("服务正在运行");
}
```

#### 5.3 SystemInfoUtils类

位于：`include/common/system/SystemInfoUtils.h`

##### 构造与析构
- `SystemInfoUtils()` - 构造函数
- `~SystemInfoUtils()` - 析构函数

##### 主要功能函数
- `bool getHostname(char* hostname, int size)` - 获取本地主机名
- `bool getLocalIP(char* ipAddr, int size)` - 获取本地IP地址
- `bool getUsername(char* username, int size)` - 获取系统用户名
- `std::string getOSVersion()` - 获取系统版本信息

##### 使用示例
```
#include "common/system/SystemInfoUtils.h"
#include "common/log/LogManager.h"

// 创建日志管理器实例
LogManager logger("system.log", LogManager::DEBUG);

// 创建系统信息工具实例
SystemInfoUtils sysInfo;

// 获取主机名
char hostname[256];
if (sysInfo.getHostname(hostname, sizeof(hostname))) {
    logger.info("主机名：%s", hostname);
} else {
    logger.error("获取主机名失败");
}

// 获取IP地址
char ipAddr[256];
if (sysInfo.getLocalIP(ipAddr, sizeof(ipAddr))) {
    logger.info("本地IP地址：%s", ipAddr);
} else {
    logger.error("获取本地IP地址失败");
}

// 获取系统版本
std::string osVersion = sysInfo.getOSVersion();
logger.info("系统版本：%s", osVersion.c_str());
```

### 6. 客户端模块测试程序

#### 6.1 client_ui_test.exe
- **功能**: 客户端UI功能测试程序
- **使用方法**: 直接运行，观察控制台输出
- **预期结果**: 成功显示连接配置界面和主控制界面
- **位置**: 位于`testC`目录下

### 7. 远程控制模块测试程序

#### 7.1 screen_capture_test.exe
- **功能**: 屏幕捕获功能测试程序
- **使用方法**: 直接运行，使用telnet连接localhost:999端口进行测试
- **预期结果**: 
  - 程序日志显示屏幕捕获和发送成功
  - telnet显示乱码是正常现象（传输的是加密的二进制图像数据）
  - 连接最终关闭是正常现象
- **位置**: 位于`testC`目录下
- **注意**: 不要使用telnet输出判断测试成功与否，应查看程序日志

#### 7.2 input_simulator_test.exe
- **功能**: 输入模拟功能测试程序
- **使用方法**: 直接运行，观察鼠标和键盘操作
- **预期结果**: 鼠标移动、点击和键盘输入操作正常执行
- **位置**: 位于`testC`目录下

#### 7.3 remote_controller_test.exe
- **功能**: 远程控制器功能测试程序
- **使用方法**: 直接运行，使用客户端连接localhost:999端口进行测试
- **预期结果**: 成功处理屏幕捕获、输入模拟和网络通信
- **位置**: 位于`testC`目录下
- **注意**: 需要专用客户端来正确验证功能

#### 7.4 client_ui_test.exe
- **功能**: 客户端UI功能测试程序
- **使用方法**: 直接运行，观察控制台输出
- **预期结果**: 成功显示连接配置界面和主控制界面
- **位置**: 位于`testC`目录下

## 问题诊断与解决方案

### ScreenCapturer模块测试说明
ScreenCapturer测试的正确验证方法：
1. 检查程序生成的日志文件（如screen_capture_test.log）
2. 确认日志中显示"屏幕捕获并发送成功"
3. 不要依赖telnet的输出来判断测试结果

telnet显示乱码是正常现象，因为：
- 传输的是二进制图像数据，不是文本
- 数据经过加密处理
- telnet是文本终端，无法正确显示二进制数据

### 完整测试环境建议
为了完整测试远程控制功能，建议：
1. 开发专用的客户端程序来接收和显示屏幕数据
2. 在隔离环境中进行完整的客户端-服务端测试
3. 验证端到端的功能，包括屏幕捕获、加密传输、解密显示等

## 项目结构

- `include/common/` - 公共基础模块头文件
- `src/common/` - 公共基础模块源文件
- `testA/` - 组员A测试程序目录
- `testB/` - 组员B测试程序目录
- `third_party/` - 第三方库
- `scripts/` - 脚本文件
- `bin/` - 编译输出目录
- `include/server/control/` - 组员C远程控制模块头文件
- `src/server/control/` - 组员C远程控制模块源文件
- `include/client/ui/` - 组员C客户端UI模块头文件
- `src/client/ui/` - 组员C客户端UI模块源文件

## 模块分工

- 组员A：公共基础模块（网络通信、加密认证、日志系统、通用工具类）
- 组员B：系统集成模块（自启动管理、服务管理、系统信息获取）
- 组员C：客户端模块

## 协作规范

- 代码提交格式：[模块名] 操作内容
- 分支管理：
  - main：主分支，仅合并测试通过的代码
  - dev：开发分支
  - feature/模块名：功能分支

## 构建说明

### 构建环境要求
- CMake 3.15或更高版本
- Visual Studio 2019/2022 (MSVC)
- Windows SDK

### 构建步骤
```
# 创建构建目录
mkdir build
cd build

# 生成构建文件
cmake ..

# 编译项目
cmake --build .

# 编译后的静态库将位于bin/目录下
```

## 模块接口说明

### 1. 网络通信模块

#### 1.1 SocketManager类

位于：`include/common/network/SocketManager.h`

##### 构造与析构
- `SocketManager()` - 构造函数，初始化网络连接状态
- `~SocketManager()` - 析构函数，释放资源

##### 主要功能函数
- `bool startServer()` - 建立服务端连接，监听客户端连接请求
- `bool sendData(const char* data, int len)` - 发送数据（自动加密）
- `int recvData(char* buffer, int maxLen)` - 接收数据（自动解密）
- `bool reconnect()` - 断线重连
- `void closeConnection()` - 关闭连接
- `bool getConnectionStatus()` - 获取连接状态

##### 使用示例
``cpp
#include "common/network/SocketManager.h"

SocketManager socketMgr;
if (socketMgr.startServer()) {
    // 发送数据
    const char* msg = "Hello World";
    socketMgr.sendData(msg, strlen(msg));
    
    // 接收数据
    char buffer[4096];
    int len = socketMgr.recvData(buffer, sizeof(buffer));
    if (len > 0) {
        // 处理接收到的数据
    }
}
```

#### 1.2 PacketParser类

位于：`include/common/network/PacketParser.h`

##### 构造与析构
- `PacketParser()` - 构造函数
- `~PacketParser()` - 析构函数

##### 主要功能函数
- `bool parseHeader(const char* headerData)` - 解析数据包头部
- `int packHeader(char* buffer, int dataLen, int cmdType)` - 封装数据包头部
- `int getDataLength() const` - 获取数据长度
- `int getCommandType() const` - 获取命令类型
- `void setDataLength(int len)` - 设置数据长度
- `void setCommandType(int type)` - 设置命令类型

##### 协议格式
- 头部：8字节（4字节数据长度 + 4字节命令类型）
- 数据区：实际数据内容

##### 使用示例
``cpp
#include "common/network/PacketParser.h"

PacketParser parser;
char header[8] = {0};
// 假设已从网络接收到头部数据
if (parser.parseHeader(header)) {
    int dataLen = parser.getDataLength();
    int cmdType = parser.getCommandType();
    // 根据数据长度和命令类型处理后续数据
}
```

### 2. 加密模块

#### 2.1 CryptoUtils类

位于：`include/common/crypto/CryptoUtils.h`

##### 构造与析构
- `CryptoUtils()` - 构造函数，初始化默认密钥
- `~CryptoUtils()` - 析构函数

##### 主要功能函数
- `int aesEncrypt(const char* input, int inputLen, char* output, int maxOutputLen)` - AES加密
- `int aesDecrypt(const char* input, int inputLen, char* output, int maxOutputLen)` - AES解密
- `bool setAesKey(const unsigned char* key, int keyLen)` - 设置AES密钥

##### 使用示例
```
#include "common/crypto/CryptoUtils.h"

CryptoUtils crypto;
const char* plaintext = "This is a secret message";
char ciphertext[256];
char decrypted[256];

// 加密
int encryptedLen = crypto.aesEncrypt(plaintext, strlen(plaintext), ciphertext, sizeof(ciphertext));

// 解密
int decryptedLen = crypto.aesDecrypt(ciphertext, encryptedLen, decrypted, sizeof(decrypted));

// 注意：在实际使用中，应使用更强的加密算法和密钥管理机制
```

### 3. 日志模块

#### 3.1 LogManager类

位于：`include/common/log/LogManager.h`

##### 构造与析构
- `LogManager(const std::string& filename = "application.log", LogLevel level = INFO)` - 构造函数
- `~LogManager()` - 析构函数

##### 日志级别
```cpp
enum LogLevel {
    DEBUG = 0,    // 调试信息
    INFO = 1,     // 一般信息
    WARNING = 2,  // 警告信息
    ERROR = 3     // 错误信息
};
```

##### 主要功能函数
- `void debug(const char* format, ...)` - 记录调试日志
- `void info(const char* format, ...)` - 记录信息日志
- `void warning(const char* format, ...)` - 记录警告日志
- `void error(const char* format, ...)` - 记录错误日志
- `void setLogLevel(LogLevel level)` - 设置日志级别
- `void setLogFileName(const std::string& filename)` - 设置日志文件名

##### 使用示例
```
#include "common/log/LogManager.h"

// 创建日志管理器实例
LogManager logger("server.log", LogManager::DEBUG);

// 记录不同级别的日志
logger.debug("这是一个调试信息：%d", 123);
logger.info("服务器已启动，监听端口：%d", 999);
logger.warning("磁盘空间不足，剩余：%d MB", 100);
logger.error("连接失败，错误码：%d", 1001);

// 更改日志级别
logger.setLogLevel(LogManager::ERROR);  // 只记录ERROR级别的日志
```

### 4. 通用工具模块

#### 4.1 Utils类

位于：`include/common/utils/Utils.h`

##### 构造与析构
- `Utils()` - 构造函数
- `~Utils()` - 析构函数

##### 主要功能函数
- `static std::vector<std::string> split(const std::string& str, const std::string& delimiter)` - 字符串分割
- `static std::string trim(const std::string& str)` - 去除字符串两端空白字符
- `static std::string toUpperCase(const std::string& str)` - 字符串转大写
- `static std::string toLowerCase(const std::string& str)` - 字符串转小写
- `static bool fileExists(const std::string& filename)` - 检查文件是否存在
- `static long getFileSize(const std::string& filename)` - 获取文件大小

##### 使用示例
```
#include "common/utils/Utils.h"

// 字符串分割
std::string str = "a,b,c,d";
std::vector<std::string> tokens = Utils::split(str, ",");
// 结果: tokens = {"a", "b", "c", "d"}

// 字符串处理
std::string text = "  Hello World  ";
std::string trimmed = Utils::trim(text);        // "Hello World"
std::string upper = Utils::toUpperCase(text);   // "  HELLO WORLD  "
std::string lower = Utils::toLowerCase(text);   // "  hello world  "

// 文件操作
bool exists = Utils::fileExists("config.txt");
long size = Utils::getFileSize("config.txt");
```

### 5. 系统集成模块

#### 5.1 AutoStartUtils类

位于：`include/common/system/AutoStartUtils.h`

##### 构造与析构
- `AutoStartUtils(LogManager& logInst)` - 构造函数，需要传入日志管理器实例
- `~AutoStartUtils()` - 析构函数

##### 主要功能函数
- `bool copyToStartup()` - 复制程序到启动文件夹实现自启动
- `bool setRegAutoStart(const char* keyName, const char* exePath)` - 设置注册表自启动项
- `bool removeRegAutoStart(const char* keyName)` - 移除注册表自启动项

##### 使用示例
```
#include "common/system/AutoStartUtils.h"
#include "common/log/LogManager.h"

// 创建日志管理器实例
LogManager logger("system.log", LogManager::DEBUG);

// 创建自启动工具实例
AutoStartUtils autoStart(logger);

// 复制程序到启动文件夹
if (autoStart.copyToStartup()) {
    logger.info("设置启动文件夹自启动成功");
} else {
    logger.error("设置启动文件夹自启动失败");
}

// 设置注册表自启动
char selfPath[MAX_PATH];
GetModuleFileNameA(NULL, selfPath, MAX_PATH);
if (autoStart.setRegAutoStart("RemoteControlService", selfPath)) {
    logger.info("设置注册表自启动成功");
} else {
    logger.error("设置注册表自启动失败");
}
```

#### 5.2 SystemService类

位于：`include/common/system/SystemService.h`

##### 构造与析构
- `SystemService(LogManager& logInst)` - 构造函数，需要传入日志管理器实例
- `~SystemService()` - 析构函数

##### 主要功能函数
- `bool startService(const wchar_t* serviceName)` - 启动服务
- `bool stopService(const wchar_t* serviceName)` - 停止服务
- `bool isServiceInstalled(const wchar_t* serviceName)` - 检查服务是否已安装
- `DWORD getServiceStatus(const wchar_t* serviceName)` - 获取服务状态
- `bool install(const wchar_t* serviceName, const wchar_t* displayName)` - 安装Windows服务
- `bool uninstall(const wchar_t* serviceName)` - 卸载Windows服务
- `void serviceMain(DWORD argc, LPWSTR* argv)` - 服务主函数
- `void serviceCtrlHandler(DWORD ctrlCode)` - 服务控制处理函数

##### 使用示例
```
#include "common/system/SystemService.h"
#include "common/log/LogManager.h"

// 创建日志管理器实例
LogManager logger("service.log", LogManager::DEBUG);

// 创建服务管理器实例
SystemService serviceManager(logger);

// 安装服务
if (serviceManager.install(L"RemoteControlService", L"Windows远程控制服务")) {
    logger.info("服务安装成功");
} else {
    logger.error("服务安装失败");
}

// 启动服务
if (serviceManager.startService(L"RemoteControlService")) {
    logger.info("服务启动成功");
} else {
    logger.error("服务启动失败");
}

// 检查服务状态
DWORD status = serviceManager.getServiceStatus(L"RemoteControlService");
if (status == SERVICE_RUNNING) {
    logger.info("服务正在运行");
}
```

#### 5.3 SystemInfoUtils类

位于：`include/common/system/SystemInfoUtils.h`

##### 构造与析构
- `SystemInfoUtils()` - 构造函数
- `~SystemInfoUtils()` - 析构函数

##### 主要功能函数
- `bool getHostname(char* hostname, int size)` - 获取本地主机名
- `bool getLocalIP(char* ipAddr, int size)` - 获取本地IP地址
- `bool getUsername(char* username, int size)` - 获取系统用户名
- `std::string getOSVersion()` - 获取系统版本信息

##### 使用示例
```
#include "common/system/SystemInfoUtils.h"
#include "common/log/LogManager.h"

// 创建日志管理器实例
LogManager logger("system.log", LogManager::DEBUG);

// 创建系统信息工具实例
SystemInfoUtils sysInfo;

// 获取主机名
char hostname[256];
if (sysInfo.getHostname(hostname, sizeof(hostname))) {
    logger.info("主机名：%s", hostname);
} else {
    logger.error("获取主机名失败");
}

// 获取IP地址
char ipAddr[256];
if (sysInfo.getLocalIP(ipAddr, sizeof(ipAddr))) {
    logger.info("本地IP地址：%s", ipAddr);
} else {
    logger.error("获取本地IP地址失败");
}

// 获取系统版本
std::string osVersion = sysInfo.getOSVersion();
logger.info("系统版本：%s", osVersion.c_str());
```

## OpenSSL编译配置说明

### 问题描述
在使用OpenSSL库进行AES加密实现时，可能会遇到编译和链接问题。

### 解决方案
1. 确保已正确安装OpenSSL开发库
2. 在编译时正确指定包含路径和库路径
3. 链接正确的OpenSSL库文件
4. 链接Windows系统库如ws2_32、iphlpapi和gdi32

### 编译命令示例
```
# 使用动态链接库
g++ -static -static-libgcc -static-libstdc++ -I./include -I"C:/Program Files/OpenSSL-Win64/include" -L"C:/Program Files/OpenSSL-Win64/lib/VC/x64/MD" -o testB/system_test testB/system_test.cpp src/common/network/SocketManager.cpp src/common/crypto/CryptoUtils.cpp src/common/network/PacketParser.cpp src/common/log/LogManager.cpp src/common/utils/Utils.cpp src/common/system/AutoStartUtils.cpp src/common/system/SystemInfoUtils.cpp src/common/system/SystemService.cpp -lws2_32 -liphlpapi -llibcrypto_static

# 或者直接指定库文件路径
g++ -static -static-libgcc -static-libstdc++ -I./include -I"C:/Program Files/OpenSSL-Win64/include" "C:/Program Files/OpenSSL-Win64/lib/VC/x64/MD/libcrypto_static.lib" -o testB/system_test testB/system_test.cpp src/common/network/SocketManager.cpp src/common/crypto/CryptoUtils.cpp src/common/network/PacketParser.cpp src/common/log/LogManager.cpp src/common/utils/Utils.cpp src/common/system/AutoStartUtils.cpp src/common/system/SystemInfoUtils.cpp src/common/system/SystemService.cpp -lws2_32 -liphlpapi -lgdi32
```

### 注意事项
1. OpenSSL 3.0中部分函数已被标记为弃用，但仍可正常使用
2. 静态链接时可能需要额外链接系统库如ws2_32和gdi32
3. 根据OpenSSL安装路径调整包含和库路径

## 管理员权限运行说明

部分测试程序需要管理员权限才能正常工作，特别是涉及以下功能的程序：
- 自启动功能（复制文件到启动文件夹、修改注册表）
- 服务管理功能（安装、启动、停止、卸载Windows服务）

### 运行方法

1. **使用批处理脚本**（推荐）
   - 双击运行`testB\run_as_admin.bat`运行系统测试程序
   - 双击运行`testB\run_service_test_as_admin.bat`运行服务测试程序

2. **手动运行**
   - 右键点击命令提示符，选择"以管理员身份运行"
   - 在管理员命令提示符中运行测试程序

## 自启动设置说明

为了让Windows远程连接软件在系统启动时自动运行，提供了以下两种自启动设置方式：

### 1. 使用脚本设置（推荐）

运行 `scripts\setup_autostart.bat` 脚本，该脚本会自动以管理员权限运行自启动设置程序。

### 2. 手动设置

1. 右键点击命令提示符，选择"以管理员身份运行"
2. 运行 `bin\autostart_setup.exe` 程序
3. 程序会自动将自身复制到启动文件夹并设置注册表自启动项

### 自启动方式说明

程序支持两种自启动方式：
1. **启动文件夹方式**：将程序复制到系统的启动文件夹中
2. **注册表方式**：在注册表中添加启动项

两种方式会同时设置，确保在各种情况下都能正常自启动。

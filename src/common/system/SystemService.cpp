#include "common/system/SystemService.h"
#include "common/network/SocketManager.h"
#include <winsvc.h>

// 全局变量
static SystemService* g_service = nullptr;

SystemService::SystemService(LogManager& logInst) : log(logInst) {
    // 初始化服务状态
    serviceStatus.dwServiceType = SERVICE_WIN32_OWN_PROCESS;
    serviceStatus.dwCurrentState = SERVICE_STOPPED;
    serviceStatus.dwControlsAccepted = SERVICE_ACCEPT_STOP | SERVICE_ACCEPT_SHUTDOWN;
    statusHandle = nullptr;
    
    // 设置全局服务实例
    g_service = this;
}

SystemService::~SystemService() {
    g_service = nullptr;
}

bool SystemService::installService(const wchar_t* serviceName, const wchar_t* displayName, const wchar_t* binaryPath) {
    SC_HANDLE schSCManager = nullptr;
    SC_HANDLE schService = nullptr;
    bool result = false;

    // 打开服务控制管理器
    schSCManager = OpenSCManager(nullptr, nullptr, SC_MANAGER_ALL_ACCESS);
    if (!schSCManager) {
        log.error("打开服务控制管理器失败，错误码：%d", GetLastError());
        return false;
    }

    // 创建服务
    schService = CreateServiceW(
        schSCManager,               // 服务控制管理器数据库句柄
        serviceName,                // 服务名称
        displayName,                // 服务显示名称
        SERVICE_ALL_ACCESS,         // 服务访问权限
        SERVICE_WIN32_OWN_PROCESS,  // 服务类型
        SERVICE_AUTO_START,         // 服务启动类型
        SERVICE_ERROR_NORMAL,       // 错误控制类型
        binaryPath,                 // 服务二进制文件路径
        nullptr,                    // 无加载顺序组
        nullptr,                    // 无标签标识
        nullptr,                    // 无依赖服务
        nullptr,                    // 本地系统账户
        nullptr                     // 无密码
    );

    if (schService) {
        log.info("服务安装成功：%S", serviceName);
        result = true;
        CloseServiceHandle(schService);
    } else {
        log.error("服务安装失败：%S，错误码：%d", serviceName, GetLastError());
    }

    CloseServiceHandle(schSCManager);
    return result;
}

bool SystemService::uninstallService(const wchar_t* serviceName) {
    SC_HANDLE schSCManager = nullptr;
    SC_HANDLE schService = nullptr;
    bool result = false;

    // 打开服务控制管理器
    schSCManager = OpenSCManager(nullptr, nullptr, SC_MANAGER_ALL_ACCESS);
    if (!schSCManager) {
        log.error("打开服务控制管理器失败，错误码：%d", GetLastError());
        return false;
    }

    // 打开服务
    schService = OpenServiceW(schSCManager, serviceName, SERVICE_ALL_ACCESS);
    if (!schService) {
        log.error("打开服务失败：%S，错误码：%d", serviceName, GetLastError());
        CloseServiceHandle(schSCManager);
        return false;
    }

    // 删除服务
    if (DeleteService(schService)) {
        log.info("服务卸载成功：%S", serviceName);
        result = true;
    } else {
        log.error("服务卸载失败：%S，错误码：%d", serviceName, GetLastError());
    }

    CloseServiceHandle(schService);
    CloseServiceHandle(schSCManager);
    return result;
}

bool SystemService::startService(const wchar_t* serviceName) {
    SC_HANDLE schSCManager = nullptr;
    SC_HANDLE schService = nullptr;
    bool result = false;

    // 打开服务控制管理器
    schSCManager = OpenSCManager(nullptr, nullptr, SC_MANAGER_ALL_ACCESS);
    if (!schSCManager) {
        log.error("打开服务控制管理器失败，错误码：%d", GetLastError());
        return false;
    }

    // 打开服务
    schService = OpenServiceW(schSCManager, serviceName, SERVICE_ALL_ACCESS);
    if (!schService) {
        log.error("打开服务失败：%S，错误码：%d", serviceName, GetLastError());
        CloseServiceHandle(schSCManager);
        return false;
    }

    // 启动服务
    if (StartServiceW(schService, 0, nullptr)) {
        log.info("服务启动成功：%S", serviceName);
        result = true;
    } else {
        log.error("服务启动失败：%S，错误码：%d", serviceName, GetLastError());
    }

    CloseServiceHandle(schService);
    CloseServiceHandle(schSCManager);
    return result;
}

bool SystemService::stopService(const wchar_t* serviceName) {
    SC_HANDLE schSCManager = nullptr;
    SC_HANDLE schService = nullptr;
    SERVICE_STATUS serviceStatus;
    bool result = false;

    // 打开服务控制管理器
    schSCManager = OpenSCManager(nullptr, nullptr, SC_MANAGER_ALL_ACCESS);
    if (!schSCManager) {
        log.error("打开服务控制管理器失败，错误码：%d", GetLastError());
        return false;
    }

    // 打开服务
    schService = OpenServiceW(schSCManager, serviceName, SERVICE_ALL_ACCESS);
    if (!schService) {
        log.error("打开服务失败：%S，错误码：%d", serviceName, GetLastError());
        CloseServiceHandle(schSCManager);
        return false;
    }

    // 停止服务
    if (ControlService(schService, SERVICE_CONTROL_STOP, &serviceStatus)) {
        log.info("服务停止成功：%S", serviceName);
        result = true;
    } else {
        log.error("服务停止失败：%S，错误码：%d", serviceName, GetLastError());
    }

    CloseServiceHandle(schService);
    CloseServiceHandle(schSCManager);
    return result;
}

bool SystemService::isServiceInstalled(const wchar_t* serviceName) {
    SC_HANDLE schSCManager = nullptr;
    SC_HANDLE schService = nullptr;
    bool result = false;

    // 打开服务控制管理器
    schSCManager = OpenSCManager(nullptr, nullptr, SC_MANAGER_ALL_ACCESS);
    if (!schSCManager) {
        log.error("打开服务控制管理器失败，错误码：%d", GetLastError());
        return false;
    }

    // 尝试打开服务
    schService = OpenServiceW(schSCManager, serviceName, SERVICE_QUERY_STATUS);
    if (schService) {
        result = true;
        CloseServiceHandle(schService);
    }

    CloseServiceHandle(schSCManager);
    return result;
}

DWORD SystemService::getServiceStatus(const wchar_t* serviceName) {
    SC_HANDLE schSCManager = nullptr;
    SC_HANDLE schService = nullptr;
    SERVICE_STATUS serviceStatus;
    DWORD result = 0;

    // 打开服务控制管理器
    schSCManager = OpenSCManager(nullptr, nullptr, SC_MANAGER_ALL_ACCESS);
    if (!schSCManager) {
        log.error("打开服务控制管理器失败，错误码：%d", GetLastError());
        return 0;
    }

    // 打开服务
    schService = OpenServiceW(schSCManager, serviceName, SERVICE_QUERY_STATUS);
    if (!schService) {
        log.error("打开服务失败：%S，错误码：%d", serviceName, GetLastError());
        CloseServiceHandle(schSCManager);
        return 0;
    }

    // 查询服务状态
    if (QueryServiceStatus(schService, &serviceStatus)) {
        result = serviceStatus.dwCurrentState;
    } else {
        log.error("查询服务状态失败：%S，错误码：%d", serviceName, GetLastError());
    }

    CloseServiceHandle(schService);
    CloseServiceHandle(schSCManager);
    return result;
}

bool SystemService::install(const wchar_t* serviceName, const wchar_t* displayName) {
    // 获取当前程序路径
    wchar_t binaryPath[MAX_PATH];
    GetModuleFileNameW(nullptr, binaryPath, MAX_PATH);
    
    // 安装服务
    return installService(serviceName, displayName, binaryPath);
}

bool SystemService::uninstall(const wchar_t* serviceName) {
    // 停止服务（如果正在运行）
    SERVICE_STATUS status;
    SC_HANDLE schSCManager = OpenSCManager(nullptr, nullptr, SC_MANAGER_ALL_ACCESS);
    if (schSCManager) {
        SC_HANDLE schService = OpenServiceW(schSCManager, serviceName, SERVICE_STOP | SERVICE_QUERY_STATUS);
        if (schService) {
            ControlService(schService, SERVICE_CONTROL_STOP, &status);
            CloseServiceHandle(schService);
        }
        CloseServiceHandle(schSCManager);
    }
    
    // 卸载服务
    return uninstallService(serviceName);
}

void SystemService::serviceMain(DWORD argc, LPWSTR* argv) {
    const wchar_t* serviceName = argv[0];
    
    // 注册服务控制处理函数
    statusHandle = RegisterServiceCtrlHandlerW(serviceName, ServiceCtrlHandler);
    if (!statusHandle) {
        log.error("注册服务控制处理函数失败，错误码：%d", GetLastError());
        return;
    }
    
    // 报告服务正在启动
    serviceStatus.dwCurrentState = SERVICE_START_PENDING;
    SetServiceStatus(statusHandle, &serviceStatus);
    
    // 初始化服务
    serviceStatus.dwCurrentState = SERVICE_RUNNING;
    serviceStatus.dwControlsAccepted = SERVICE_ACCEPT_STOP | SERVICE_ACCEPT_SHUTDOWN;
    SetServiceStatus(statusHandle, &serviceStatus);
    
    log.info("服务已启动：%S", serviceName);
    
    // 服务主循环
    // 这里应该调用组员A的SocketManager来监听连接
    SocketManager socketManager;
    if (socketManager.startServer()) {
        log.info("服务器启动成功，等待客户端连接");
        // 保持服务运行
        while (serviceStatus.dwCurrentState == SERVICE_RUNNING) {
            Sleep(1000); // 每秒检查一次服务状态
        }
    } else {
        log.error("服务器启动失败");
    }
    
    // 报告服务已停止
    serviceStatus.dwCurrentState = SERVICE_STOPPED;
    SetServiceStatus(statusHandle, &serviceStatus);
    
    log.info("服务已停止：%S", serviceName);
}

void SystemService::serviceCtrlHandler(DWORD ctrlCode) {
    switch (ctrlCode) {
        case SERVICE_CONTROL_STOP:
        case SERVICE_CONTROL_SHUTDOWN:
            serviceStatus.dwCurrentState = SERVICE_STOP_PENDING;
            SetServiceStatus(statusHandle, &serviceStatus);
            // 在实际应用中，这里应该通知主循环退出
            break;
            
        default:
            break;
    }
}

// 全局服务函数实现
void WINAPI ServiceMain(DWORD argc, LPWSTR* argv) {
    if (g_service) {
        g_service->serviceMain(argc, argv);
    }
}

void WINAPI ServiceCtrlHandler(DWORD ctrlCode) {
    if (g_service) {
        g_service->serviceCtrlHandler(ctrlCode);
    }
}
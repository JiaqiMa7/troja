#include "common/system/AutoStartUtils.h"
#include "common/system/SystemInfoUtils.h"
#include "common/system/SystemService.h"
#include "common/log/LogManager.h"
#include <iostream>
#include <windows.h>

bool IsRunAsAdministrator() {
    BOOL fIsRunAsAdmin = FALSE;
    DWORD dwError = ERROR_SUCCESS;
    PSID pAdministratorsGroup = NULL;

    // Allocate and initialize a SID of the administrators group.
    SID_IDENTIFIER_AUTHORITY NtAuthority = SECURITY_NT_AUTHORITY;
    if (!AllocateAndInitializeSid(
        &NtAuthority, 
        2, 
        SECURITY_BUILTIN_DOMAIN_RID, 
        DOMAIN_ALIAS_RID_ADMINS, 
        0, 0, 0, 0, 0, 0, 
        &pAdministratorsGroup)) {
        dwError = GetLastError();
        goto Cleanup;
    }

    // Determine whether the SID of administrators group is enabled in 
    // the primary access token of the process.
    if (!CheckTokenMembership(NULL, pAdministratorsGroup, &fIsRunAsAdmin)) {
        dwError = GetLastError();
        goto Cleanup;
    }

Cleanup:
    // Centralized cleanup for all allocated resources.
    if (pAdministratorsGroup) {
        FreeSid(pAdministratorsGroup);
        pAdministratorsGroup = NULL;
    }

    // Throw the error if something failed in the function.
    if (ERROR_SUCCESS != dwError) {
        throw dwError;
    }

    return fIsRunAsAdmin;
}

int main() {
    // 创建日志管理器
    LogManager logger("system_test.log", LogManager::LOG_DEBUG);
    logger.info("开始系统模块测试");
    
    // 检查是否以管理员权限运行
    if (!IsRunAsAdministrator()) {
        logger.warning("当前未以管理员权限运行，部分功能（如自启动、服务管理）可能无法正常工作");
        std::cout << "警告：当前未以管理员权限运行，部分功能可能无法正常工作" << std::endl;
    }
    
    // 测试自启动工具
    logger.info("测试自启动工具");
    AutoStartUtils autoStart(logger);
    
    // 测试复制到启动文件夹
    if (autoStart.copyToStartup()) {
        logger.info("复制到启动文件夹成功");
    } else {
        logger.error("复制到启动文件夹失败，错误码：%d", GetLastError());
        if (GetLastError() == 5) {
            logger.info("提示：请以管理员权限运行此程序以测试自启动功能");
        }
    }
    
    // 测试注册表自启动
    char selfPath[MAX_PATH];
    GetModuleFileNameA(NULL, selfPath, MAX_PATH);
    if (autoStart.setRegAutoStart("SystemTestService", selfPath)) {
        logger.info("设置注册表自启动成功");
    } else {
        logger.error("设置注册表自启动失败，错误码：%d", GetLastError());
        if (GetLastError() == 5) {
            logger.info("提示：请以管理员权限运行此程序以测试注册表自启动功能");
        }
    }
    
    // 测试系统信息工具
    logger.info("测试系统信息工具");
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
    
    // 获取用户名
    char username[256];
    if (sysInfo.getUsername(username, sizeof(username))) {
        logger.info("用户名：%s", username);
    } else {
        logger.error("获取用户名失败");
    }
    
    // 获取系统版本
    std::string osVersion = sysInfo.getOSVersion();
    logger.info("系统版本：%s", osVersion.c_str());
    
    // 测试服务管理
    logger.info("测试服务管理");
    SystemService serviceManager(logger);
    
    // 注意：服务安装和启动需要管理员权限，普通测试可能失败
    logger.info("系统模块测试完成");
    
    return 0;
}
#include "common/system/AutoStartUtils.h"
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
    LogManager logger("autostart_setup.log", LogManager::LOG_INFO);
    
    std::cout << "Windows远程连接软件自启动设置工具" << std::endl;
    std::cout << "===================================" << std::endl;
    
    // 检查是否以管理员权限运行
    if (!IsRunAsAdministrator()) {
        std::cout << "错误：此程序需要管理员权限才能设置自启动功能。" << std::endl;
        std::cout << "请右键点击程序并选择'以管理员身份运行'。" << std::endl;
        logger.error("程序未以管理员权限运行，无法设置自启动");
        system("pause");
        return 1;
    }
    
    std::cout << "正在设置自启动功能..." << std::endl;
    logger.info("开始设置自启动功能");
    
    // 创建自启动工具实例
    AutoStartUtils autoStart(logger);
    
    // 获取当前程序路径
    char selfPath[MAX_PATH];
    if (GetModuleFileNameA(NULL, selfPath, MAX_PATH) == 0) {
        std::cout << "错误：无法获取程序路径" << std::endl;
        logger.error("获取程序路径失败");
        system("pause");
        return 1;
    }
    
    std::cout << "当前程序路径: " << selfPath << std::endl;
    logger.info("当前程序路径：%s", selfPath);
    
    // 设置启动文件夹自启动
    std::cout << "1. 设置启动文件夹自启动..." << std::endl;
    if (autoStart.copyToStartup()) {
        std::cout << "   [成功] 程序已复制到启动文件夹" << std::endl;
        logger.info("启动文件夹自启动设置成功");
    } else {
        std::cout << "   [失败] 无法复制程序到启动文件夹" << std::endl;
        logger.error("启动文件夹自启动设置失败");
    }
    
    // 设置注册表自启动
    std::cout << "2. 设置注册表自启动..." << std::endl;
    if (autoStart.setRegAutoStart("RemoteControlService", selfPath)) {
        std::cout << "   [成功] 注册表自启动项已设置" << std::endl;
        logger.info("注册表自启动设置成功");
    } else {
        std::cout << "   [失败] 无法设置注册表自启动项" << std::endl;
        logger.error("注册表自启动设置失败");
    }
    
    std::cout << std::endl;
    std::cout << "自启动设置完成！" << std::endl;
    std::cout << "程序将在系统启动时自动运行。" << std::endl;
    logger.info("自启动设置完成");
    
    system("pause");
    return 0;
}
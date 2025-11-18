#include "common/system/SystemService.h"
#include "common/log/LogManager.h"
#include <iostream>
#include <windows.h>

int main() {
    // 创建日志管理器
    LogManager logger("service_test.log", LogManager::LOG_DEBUG);
    logger.info("开始服务管理功能测试");
    
    // 创建服务管理器实例
    SystemService serviceManager(logger);
    
    // 定义服务名称和显示名称
    const wchar_t* serviceName = L"RemoteControlTestService";
    const wchar_t* displayName = L"远程控制测试服务";
    
    // 检查服务是否已安装
    if (serviceManager.isServiceInstalled(serviceName)) {
        logger.info("服务已存在，先卸载服务");
        if (serviceManager.uninstall(serviceName)) {
            logger.info("服务卸载成功");
        } else {
            logger.error("服务卸载失败");
        }
    }
    
    // 安装服务
    logger.info("安装服务：%S", serviceName);
    if (serviceManager.install(serviceName, displayName)) {
        logger.info("服务安装成功");
        
        // 启动服务
        logger.info("启动服务：%S", serviceName);
        if (serviceManager.startService(serviceName)) {
            logger.info("服务启动成功");
            
            // 检查服务状态
            DWORD status = serviceManager.getServiceStatus(serviceName);
            switch (status) {
                case SERVICE_RUNNING:
                    logger.info("服务状态：正在运行");
                    break;
                case SERVICE_STOPPED:
                    logger.info("服务状态：已停止");
                    break;
                case SERVICE_START_PENDING:
                    logger.info("服务状态：启动中");
                    break;
                case SERVICE_STOP_PENDING:
                    logger.info("服务状态：停止中");
                    break;
                default:
                    logger.info("服务状态：未知 (%d)", status);
                    break;
            }
            
            // 停止服务
            logger.info("停止服务：%S", serviceName);
            if (serviceManager.stopService(serviceName)) {
                logger.info("服务停止成功");
            } else {
                logger.error("服务停止失败");
            }
        } else {
            logger.error("服务启动失败");
        }
        
        // 卸载服务
        logger.info("卸载服务：%S", serviceName);
        if (serviceManager.uninstall(serviceName)) {
            logger.info("服务卸载成功");
        } else {
            logger.error("服务卸载失败");
        }
    } else {
        logger.error("服务安装失败");
    }
    
    logger.info("服务管理功能测试完成");
    return 0;
}
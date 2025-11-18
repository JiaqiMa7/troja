@echo off
echo Windows远程连接软件服务卸载脚本
echo.

REM 检查是否以管理员权限运行
net session >nul 2>&1
if %errorLevel% neq 0 (
    echo 错误：请以管理员权限运行此脚本
    pause
    exit /b
)

REM 设置服务名称
set SERVICE_NAME=RemoteControlService

echo 正在卸载服务：%SERVICE_NAME%
echo.

REM 停止服务
sc stop %SERVICE_NAME% >nul 2>&1
if %errorLevel% equ 0 (
    echo 服务已停止
) else (
    echo 服务未运行或停止失败
)

REM 删除服务
sc delete %SERVICE_NAME% >nul 2>&1
if %errorLevel% equ 0 (
    echo 服务卸载成功
) else (
    echo 服务卸载失败，可能服务不存在
)

echo.
echo 卸载完成
pause
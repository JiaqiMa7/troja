@echo off
echo Windows远程连接软件服务安装脚本
echo.

REM 检查是否以管理员权限运行
net session >nul 2>&1
if %errorLevel% neq 0 (
    echo 错误：请以管理员权限运行此脚本
    pause
    exit /b
)

REM 设置服务名称和显示名称
set SERVICE_NAME=RemoteControlService
set DISPLAY_NAME=Windows远程控制服务

echo 正在安装服务：%SERVICE_NAME%
echo 显示名称：%DISPLAY_NAME%
echo.

REM 安装服务（假设可执行文件在bin目录下）
REM 注意：这里需要根据实际可执行文件路径进行修改
if exist "..\bin\RemoteServer.exe" (
    REM 使用sc命令安装服务
    sc create %SERVICE_NAME% binPath= "%CD%\..\bin\RemoteServer.exe" DisplayName= "%DISPLAY_NAME%" start= auto
    if %errorLevel% equ 0 (
        echo 服务安装成功
        sc description %SERVICE_NAME% "提供Windows远程控制功能"
        echo 正在启动服务...
        sc start %SERVICE_NAME%
        if %errorLevel% equ 0 (
            echo 服务启动成功
        ) else (
            echo 服务启动失败，请手动启动
        )
    ) else (
        echo 服务安装失败
    )
) else (
    echo 错误：找不到RemoteServer.exe，请确保已编译项目
)

echo.
echo 安装完成
pause
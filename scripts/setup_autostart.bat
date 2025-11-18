@echo off
echo Windows远程连接软件自启动设置工具
echo ==================================
echo.

REM 检查bin目录中是否存在autostart_setup.exe
if not exist "bin\autostart_setup.exe" (
    echo 错误：找不到自启动设置程序(bin\autostart_setup.exe)
    echo 请先编译程序后再运行此脚本
    pause
    exit /b
)

echo 正在以管理员权限运行自启动设置程序...
echo.

REM 使用PowerShell以管理员权限启动程序
powershell -Command "Start-Process bin\autostart_setup.exe -Verb RunAs"

echo.
echo 程序已启动，请在弹出的用户账户控制窗口中点击"是"以继续。
echo 设置完成后，本软件将在系统启动时自动运行。
pause
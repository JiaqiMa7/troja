@echo off
echo 正在以管理员权限运行服务测试程序...
echo.

REM 使用PowerShell以管理员权限启动程序
powershell -Command "Start-Process testB\service_test.exe -Verb RunAs"

echo.
echo 程序已启动，请在弹出的用户账户控制窗口中点击"是"以继续。
pause
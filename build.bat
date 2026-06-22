@echo off
setlocal

if not exist data mkdir data

g++ -std=c++14 -Wall -Wextra -Iinclude ^
    src/main.cpp src/Customer.cpp src/SecurityUtils.cpp ^
    src/FileManager.cpp src/Bank.cpp ^
    -o BankManagementApplication.exe

if %ERRORLEVEL% NEQ 0 (
    echo Build failed.
    exit /b 1
)

echo Build successful. Run BankManagementApplication.exe to start.

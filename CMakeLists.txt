cmake_minimum_required(VERSION 3.16)
project(BankManagementApplication LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(BankManagementApplication
    src/main.cpp
    src/Customer.cpp
    src/SecurityUtils.cpp
    src/FileManager.cpp
    src/Bank.cpp
)

target_include_directories(BankManagementApplication PRIVATE include)

if(MSVC)
    target_compile_options(BankManagementApplication PRIVATE /W4)
else()
    target_compile_options(BankManagementApplication PRIVATE -Wall -Wextra -Wpedantic)
endif()

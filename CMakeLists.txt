cmake_minimum_required(VERSION 3.16)
project(BankCore LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(BankCore
    src/main.cpp
    src/BankAccount.cpp
    src/SavingsAccount.cpp
    src/CheckingAccount.cpp
    src/BankManager.cpp
)

target_include_directories(BankCore PRIVATE include)

if (MSVC)
    target_compile_options(BankCore PRIVATE /W4)
else()
    target_compile_options(BankCore PRIVATE -Wall -Wextra -Wpedantic)
endif()

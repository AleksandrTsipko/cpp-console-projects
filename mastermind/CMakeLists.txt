cmake_minimum_required(VERSION 3.15)

project(Mastermind
    VERSION 1.0
    DESCRIPTION "Console-based 5-digit Mastermind code-breaking game written in C++"
    LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(mastermind src/Mastermind.cpp)

if(MSVC)
    target_compile_definitions(mastermind PRIVATE _CRT_SECURE_NO_WARNINGS)
    target_compile_options(mastermind PRIVATE /W3 /permissive-)
else()
    target_compile_options(mastermind PRIVATE -Wall -Wextra)
endif()

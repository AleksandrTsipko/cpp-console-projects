cmake_minimum_required(VERSION 3.15)

project(UniversityStudentSystem
    VERSION 1.0
    DESCRIPTION "Menu-driven university student records, course registration, and GPA/CPA calculation system in C++"
    LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(university_system src/UniversitySystem.cpp)

if(MSVC)
    target_compile_definitions(university_system PRIVATE _CRT_SECURE_NO_WARNINGS)
    target_compile_options(university_system PRIVATE /W3 /permissive-)
else()
    target_compile_options(university_system PRIVATE -Wall -Wextra)
endif()

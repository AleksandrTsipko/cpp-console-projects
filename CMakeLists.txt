cmake_minimum_required(VERSION 3.15)

project(ProgrammingPrinciples2
    VERSION 1.0
    DESCRIPTION "First-year C++ console applications: Mastermind and University Student Management System"
    LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_subdirectory(mastermind)
add_subdirectory(university-student-system)

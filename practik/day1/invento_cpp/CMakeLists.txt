cmake_minimum_required(VERSION 3.16)
project(InventoCPP LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(InventoCPP
    src/main.cpp
    src/Inventory.cpp
    src/SearchModule.cpp
    src/AuditModule.cpp
    src/FileModule.cpp
)

target_include_directories(InventoCPP PRIVATE include)

cmake_minimum_required(VERSION 4.3)
project(Snapshot)

set(CMAKE_CXX_STANDARD 20)

add_executable(Snapshot main.cpp
        SaveableObject.cpp
        SaveableObject.h
        GUIDMaker.cpp
        GUIDMaker.h
        SaveSystem.cpp
        SaveSystem.h
)

target_link_directories(Snapshot PRIVATE nlohmann)

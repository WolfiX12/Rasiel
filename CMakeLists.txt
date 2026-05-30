cmake_minimum_required(VERSION 3.28)
project(untitled1)

set(CMAKE_CXX_STANDARD 17)

add_executable(untitled1 main.cpp)

target_link_libraries(untitled1
        raylib
        GL
        m
        pthread
        dl
        rt
        X11
)
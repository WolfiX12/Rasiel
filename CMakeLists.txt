cmake_minimum_required(VERSION 3.28)
project(Battleship3D)

set(CMAKE_CXX_STANDARD 17)

add_executable(Battleship3D main.cpp
        Rasiel/Rasiel.h
        Classes/Player.h)

target_link_libraries(Battleship3D
        raylib
        GL
        m
        pthread
        dl
        rt
        X11
)
cmake_minimum_required(VERSION 4.2)
project(Ozone)

set(CMAKE_CXX_STANDARD 26)

add_executable(Ozone main.cpp
        commands/help.cpp
        commands/info.cpp
        commands/version.cpp
        commands/hardware.cpp
        commands.hpp
        commands/ozoneshell.cpp)

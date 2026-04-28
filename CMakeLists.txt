cmake_minimum_required(VERSION 3.27)
project(Task_3)

set(CMAKE_CXX_STANDARD 14)

include_directories(.)

add_executable(Task_3
        codetest.txt
        Instruction.cpp
        Instruction.h
        Machine.cpp
        Machine.h
        Main.cpp
        test2.txt)

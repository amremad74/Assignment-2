cmake_minimum_required(VERSION 4.3)
project(Assignment_2)

set(CMAKE_CXX_STANDARD 14)

include_directories(Instruction_framework)

add_executable(Assignment_2
        Assignment_2/main.cpp
        Assignment_2/Machine.cpp
        Assignment_2/Register.cpp
        Assignment_2/Memory.cpp
        Assignment_2/Screen.cpp
        Assignment_2/Instruction.cpp
        Assignment_2/Load.cpp
        Assignment_2/Store.cpp
        Assignment_2/Move.cpp
        Assignment_2/Add.cpp
        Assignment_2/Logic.cpp
        Assignment_2/Rotate.cpp
        Assignment_2/Jump.cpp
        Assignment_2/Stop.cpp)

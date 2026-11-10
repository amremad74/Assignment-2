cmake_minimum_required(VERSION 4.3)
project(Vole_GUI)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(

        Vole_GUI
        gui_main.cpp MainWindow.cpp MainWindow.h
        Machine.cpp Register.cpp Memory.cpp Screen.cpp
        Instruction.cpp Load.cpp Store.cpp Move.cpp Add.cpp
        Logic.cpp Rotate.cpp Jump.cpp Stop.cpp

        main.cpp
        Machine.cpp
        Register.cpp
        Memory.cpp
        Screen.cpp
        Instruction.cpp
        Load.cpp
        Store.cpp
        Move.cpp
        Add.cpp
        Logic.cpp
        Rotate.cpp
        Jump.cpp
        Stop.cpp
        )

target_link_libraries(Vole_GUI Qt6::Widgets)

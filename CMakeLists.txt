cmake_minimum_required(VERSION 3.16)
project(MyQtApp)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(MyQtApp
    main.cpp
    widget.cpp
    logic.cpp
)

target_link_libraries(MyQtApp PRIVATE Qt6::Widgets)

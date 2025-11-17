cmake_minimum_required(VERSION 3.16)
project(SmartPharm)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_AUTOMOC ON)
find_package(Qt6 REQUIRED COMPONENTS Core Widgets Sql)
add_executable(SmartPharm
    src/main.cpp
    src/mainwindow.cpp
    src/sensorwidget.cpp
    include/mainwindow.h
    include/sensorwidget.h
)
target_include_directories(SmartPharm PUBLIC include)
target_link_libraries(SmartPharm Qt6::Core Qt6::Widgets Qt6::Sql)

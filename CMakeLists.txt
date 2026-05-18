cmake_minimum_required(VERSION 3.16)

project(Q3 VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets)

add_executable(Q3
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    validatingdelegate.cpp
    validatingdelegate.h
)

target_link_libraries(Q3 PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
)
cmake_minimum_required(VERSION 3.21)

project(QtStudy LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_add_executable(QtStudy
    src/BlockDefinitions.cpp
    src/BlockDefinitions.h
    src/BlockItem.cpp
    src/BlockItem.h
    src/CanvasScene.cpp
    src/CanvasScene.h
    src/PaletteBlock.cpp
    src/PaletteBlock.h
    src/main.cpp
)

target_link_libraries(QtStudy PRIVATE Qt6::Widgets)

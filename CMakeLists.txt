cmake_minimum_required(VERSION 3.10)

project(VideoCaptureApp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt5 REQUIRED COMPONENTS Widgets)
find_package(OpenCV REQUIRED)

add_executable(VideoCaptureApp
    src/main.cpp
    src/mainwindow.cpp
    src/Videoworker.cpp
    include/mainwindow.h     
    include/Videoworker.h    
)

target_include_directories(VideoCaptureApp PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(VideoCaptureApp PRIVATE
    Qt5::Widgets
    ${OpenCV_LIBS}
)
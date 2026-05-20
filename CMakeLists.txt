cmake_minimum_required(VERSION 4.2)
project(image_processing)

set(CMAKE_CXX_STANDARD 20)

set(COMMON_SOURCES
        Image.cpp
        Size.cpp
        Point.cpp
        Rectangle.cpp
        ImageProcessing.cpp
        drawingModule.cpp)

add_executable(image_processing
        main.cpp
        ${COMMON_SOURCES})

add_executable(image_processing_tests
        test_main.cpp
        ${COMMON_SOURCES})

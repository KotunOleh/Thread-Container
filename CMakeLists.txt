cmake_minimum_required(VERSION 3.16)

project(lab4 VERSION 1.0)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED True)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Threads REQUIRED)

set(SOURCES
    main.cpp
    container.cpp
)

add_executable(lab4 ${SOURCES})

target_link_libraries(lab4 PRIVATE Threads::Threads)
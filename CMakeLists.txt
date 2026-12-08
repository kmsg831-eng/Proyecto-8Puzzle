cmake_minimum_required(VERSION 3.21)
project(8Puzzle LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SFML 3 COMPONENTS Graphics Window System REQUIRED)

add_executable(8Puzzle
    main.cpp
    Grafo.cpp
    Estado.cpp
    algortmoA.cpp
)
target_link_libraries(8Puzzle PRIVATE SFML::Graphics SFML::Window SFML::System)

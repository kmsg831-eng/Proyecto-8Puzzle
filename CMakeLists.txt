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

# Copia la fuente junto al .exe
if(EXISTS ${CMAKE_SOURCE_DIR}/VT323)
    add_custom_command(TARGET 8Puzzle POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
                ${CMAKE_SOURCE_DIR}/VT323
                $<TARGET_FILE_DIR:8Puzzle>/VT323
    )
endif()

# Copia las imagenes junto al .exe
if(EXISTS ${CMAKE_SOURCE_DIR}/imagenes)
    add_custom_command(TARGET 8Puzzle POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
                ${CMAKE_SOURCE_DIR}/imagenes
                $<TARGET_FILE_DIR:8Puzzle>/imagenes
    )
endif()
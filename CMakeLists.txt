cmake_minimum_required(VERSION 3.16)

project(Game-kyrsach LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SFML 3 REQUIRED COMPONENTS Graphics Window System Audio)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)

add_executable(Game-kyrsach main.cpp ${SOURCES})

target_include_directories(Game-kyrsach PRIVATE include)

target_link_libraries(Game-kyrsach PRIVATE
    SFML::Graphics
    SFML::Window
    SFML::System
    SFML::Audio
)
cmake_minimum_required(VERSION 4.1)
project(pong)

set(CMAKE_CXX_STANDARD 26)
find_package(raylib REQUIRED)

add_executable(Pong src/main.cpp src/paddle.cpp src/ball.cpp src/game.cpp)

target_include_directories(Pong PRIVATE include)
target_link_libraries(Pong PRIVATE raylib)

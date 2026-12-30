cmake_minimum_required(VERSION 3.20)
project(bf2 VERSION 1.0 LANGUAGES C CXX)

add_library(bf2buffer STATIC src/bf2/buffer.c)

add_library(bf2 STATIC src/bf2/main.c)

target_link_libraries(bf2 PUBLIC bf2buffer)

add_executable(bf2c test/bf2c/src/main.c)

target_link_libraries(bf2c PRIVATE bf2)

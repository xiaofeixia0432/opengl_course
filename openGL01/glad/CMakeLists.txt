cmake_minimum_required(VERSION 3.10)
project(glad_lib)

add_library(glad SHARED src/glad.c)

# 头文件目录
 target_include_directories(glad PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

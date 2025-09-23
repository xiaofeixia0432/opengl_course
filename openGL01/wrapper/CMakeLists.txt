cmake_minimum_required(VERSION 3.10)
project(wrapper)

add_library(wrapper STATIC checkError.cpp)

# 添加glad头文件路径，确保可以找到glad/glad.h
target_include_directories(wrapper PUBLIC ${CMAKE_CURRENT_SOURCE_DIR} ../glad/include)

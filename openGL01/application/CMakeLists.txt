cmake_minimum_required(VERSION 3.10)
project(application)

add_library(application STATIC app.cpp)

# 添加glad头文件路径，确保可以找到glad/glad.h
target_include_directories(application PUBLIC ${CMAKE_CURRENT_SOURCE_DIR} ../glad/include)

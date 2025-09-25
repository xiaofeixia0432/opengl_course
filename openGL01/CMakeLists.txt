# 查找GLFW库
find_package(PkgConfig REQUIRED)
pkg_search_module(GLFW REQUIRED glfw3)


# 指定CMake的最低版本要求，确保兼容性
cmake_minimum_required(VERSION 3.10)
# 定义项目名称为OpenGL01
project(OpenGL01)
# 设置C++标准为C++17
set(CMAKE_CXX_STANDARD 17)
# 增加一个全局的预编译宏DEBUG
add_definitions(-DDEBUG)

file(GLOB ASSETS  "./assets" "thirdParty")
file(COPY ${ASSETS} DESTINATION ${CMAKE_BINARY_DIR})

add_subdirectory(glad)
add_subdirectory(wrapper)

add_subdirectory(glframework)
add_subdirectory(application)

# 搜集当前目录下所有源文件
aux_source_directory(. SRC_LIST)



# 本工程主程序文件以及输出程序名称
add_executable(OpenGL01 ${SRC_LIST})
target_link_libraries(OpenGL01 PRIVATE stb_image_impl)

# 链接glad、wrapper、application、glframework、stb_image_impl静态库和GLFW库
target_link_libraries(OpenGL01 PRIVATE glad wrapper application glframework stb_image_impl ${GLFW_LIBRARIES})
# 添加glad、wrapper、application、glframework和GLFW头文件路径
target_include_directories(OpenGL01 PRIVATE glad/include wrapper application glframework ${GLFW_INCLUDE_DIRS})




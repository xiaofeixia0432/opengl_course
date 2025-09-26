add_library(glframework STATIC
    shader.cpp
    texture.cpp
)

target_include_directories(glframework PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/glad/include
    ${CMAKE_CURRENT_SOURCE_DIR}/../wrapper
)

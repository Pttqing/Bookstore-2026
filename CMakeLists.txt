cmake_minimum_required(VERSION 3.16)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
project(code)
set(CMAKE_CXX_STANDARD 17)
add_compile_options(-Wall -Wextra)

file(GLOB SOURCES "src/*.cpp")
add_executable(code ${SOURCES})
target_include_directories(code PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

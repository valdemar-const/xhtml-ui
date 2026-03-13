cmake_minimum_required(VERSION 3.30)

project(xhtml-ui VERSION 1.0 LANGUAGES C CXX)

set(target ${PROJECT_NAME})
add_library(${target} INTERFACE)
target_include_directories(${target} INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_compile_features(${target} INTERFACE cxx_std_23)
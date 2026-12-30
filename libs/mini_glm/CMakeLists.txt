cmake_minimum_required(VERSION 3.22.1)

project(mini_glm VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED True)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_library(mini_glm INTERFACE)
target_include_directories(mini_glm INTERFACE
	${CMAKE_CURRENT_SOURCE_DIR}/include
  ${CMAKE_CURRENT_SOURCE_DIR}/include/vk_vector
  ${CMAKE_CURRENT_SOURCE_DIR}/include/vk_matrice
)


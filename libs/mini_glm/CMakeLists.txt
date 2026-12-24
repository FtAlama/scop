cmake_minimum_required(VERSION 4.3.1)

set(APP_NAME mini_glm)

project(${APP_NAME} VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED True)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(${APP_NAME}
	src/main.cpp
)

target_compile_options(${APP_NAME} PRIVATE
    -Wall
		-Werror
    -Wextra
)

target_include_directories(${APP_NAME}
	PRIVATE
	include
)

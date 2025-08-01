cmake_minimum_required(VERSION 3.15)
project(Craft C)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_BUILD_TYPE Debug)

add_subdirectory(lib/glfw)
add_subdirectory(lib/cglm)

add_library(glad STATIC lib/glad/src/glad.c)
target_include_directories(glad PUBLIC lib/glad/include)

include_directories(lib/stb)
include_directories(lib/fastnoise)

file(GLOB_RECURSE SRC_FILES CONFIGURE_DEPENDS src/*.c src/*.h)
add_executable(craft ${SRC_FILES})

target_link_libraries(craft PRIVATE glad glfw cglm)
target_include_directories(craft PRIVATE 
	lib/glad/include
	lib/glfw/include
	lib/cglm/include
)

if (MSVC)
    target_compile_options(craft PRIVATE /W4)
else()
    target_compile_options(craft PRIVATE -Wall -Wextra -Wpedantic)
    target_link_options(craft PRIVATE)
endif()

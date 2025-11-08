cmake_minimum_required(VERSION 3.20)

project(Cpp23CoodleProject)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(main src/main.cpp src/mat4.cpp src/vec4_mat4.cpp src/vec3.cpp src/vec3_vec4.cpp)


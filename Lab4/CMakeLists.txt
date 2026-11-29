cmake_minimum_required(VERSION 3.10)
project(GF2_251_NB_Arithmetic)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

include_directories(code)

add_executable(lab4_nb
    code/main.cpp
    code/FieldElement251_NB.cpp
)

target_compile_options(lab4_nb PRIVATE -O3)
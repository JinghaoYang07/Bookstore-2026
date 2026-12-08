cmake_minimum_required(VERSION 3.16)
project(Bookstore LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(code
    src/main.cpp
    src/account.cpp
    src/Repository.cpp
)

target_include_directories(code PRIVATE src)

target_compile_options(code PRIVATE -O2)
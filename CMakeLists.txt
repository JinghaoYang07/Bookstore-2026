cmake_minimum_required(VERSION 3.16)
project(Bookstore LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Add implementation .cpp files here as you create them.
# Keep tests with their own main() in separate executable targets.
add_executable(code
    src/main.cpp
)

target_include_directories(code PRIVATE src)

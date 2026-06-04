cmake_minimum_required(VERSION 3.10)
project(LibraryManagementSystem CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(library
    src/main.cpp
    src/Book.cpp
    src/Member.cpp
    src/Library.cpp
)

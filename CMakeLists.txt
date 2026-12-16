cmake_minimum_required(VERSION 3.16)
project(Bookstore2026 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(code
    src/main.cpp
    src/account.cpp
    src/bookstore.cpp
    src/character.cpp
    src/book.cpp
    src/logger.cpp
)

target_include_directories(code PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/src/include
)

cmake_minimum_required(VERSION 3.20)
project(blog_backend CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_subdirectory(src/cache)
add_subdirectory(src/auth)
add_subdirectory(src/db)
add_subdirectory(src/api)

add_executable(blog_server src/main.cpp)
target_link_libraries(blog_server PRIVATE blog_db blog_api)

enable_testing()
add_subdirectory(tests)

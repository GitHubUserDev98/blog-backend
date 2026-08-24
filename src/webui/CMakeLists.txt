include(FetchContent)

FetchContent_Declare(
    json
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG v3.11.3
)
FetchContent_MakeAvailable(json)

FetchContent_Declare(
    httplib
    GIT_REPOSITORY https://github.com/yhirose/cpp-httplib.git
    GIT_TAG v0.49.0
)
FetchContent_MakeAvailable(httplib)

add_executable(blog_webui main.cpp blog_client.cpp)
target_include_directories(blog_webui PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_link_libraries(blog_webui PRIVATE blog_proto nlohmann_json::nlohmann_json httplib::httplib)

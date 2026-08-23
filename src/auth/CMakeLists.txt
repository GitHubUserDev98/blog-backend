include(FetchContent)
FetchContent_Declare(
    json
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG v3.11.3
)
FetchContent_MakeAvailable(json)

find_package(OpenSSL REQUIRED)

add_library(blog_auth STATIC jwt.cpp)
target_include_directories(blog_auth PUBLIC ${CMAKE_SOURCE_DIR}/include)
target_link_libraries(blog_auth PUBLIC nlohmann_json::nlohmann_json OpenSSL::Crypto)

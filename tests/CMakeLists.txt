include(FetchContent)
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.18.0
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(blog_tests lru_cache_test.cpp post_repository_test.cpp)
target_link_libraries(blog_tests PRIVATE gtest_main blog_cache blog_db)
target_include_directories(blog_tests PRIVATE ${CMAKE_SOURCE_DIR}/include)

include(GoogleTest)
gtest_discover_tests(blog_tests)

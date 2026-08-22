find_package(mongocxx CONFIG REQUIRED)
find_package(bsoncxx CONFIG REQUIRED)

add_library(blog_db STATIC mongo_client.cpp user_repository.cpp post_repository.cpp)
target_include_directories(blog_db PUBLIC ${CMAKE_SOURCE_DIR}/include)
target_link_libraries(blog_db PUBLIC mongo::mongocxx_shared mongo::bsoncxx_shared blog_cache)

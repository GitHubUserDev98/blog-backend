find_package(PkgConfig REQUIRED)
pkg_check_modules(GRPCPP REQUIRED IMPORTED_TARGET grpc++)
pkg_check_modules(PROTOBUF REQUIRED IMPORTED_TARGET protobuf)

find_program(PROTOC_EXECUTABLE protoc REQUIRED)
find_program(GRPC_CPP_PLUGIN_EXECUTABLE grpc_cpp_plugin REQUIRED)

set(PROTO_FILE ${CMAKE_SOURCE_DIR}/proto/blog_service.proto)
set(GENERATED_DIR ${CMAKE_CURRENT_BINARY_DIR}/generated)
file(MAKE_DIRECTORY ${GENERATED_DIR})

set(PROTO_SRCS ${GENERATED_DIR}/blog_service.pb.cc)
set(PROTO_HDRS ${GENERATED_DIR}/blog_service.pb.h)
set(GRPC_SRCS  ${GENERATED_DIR}/blog_service.grpc.pb.cc)
set(GRPC_HDRS  ${GENERATED_DIR}/blog_service.grpc.pb.h)

add_custom_command(
    OUTPUT ${PROTO_SRCS} ${PROTO_HDRS} ${GRPC_SRCS} ${GRPC_HDRS}
    COMMAND ${PROTOC_EXECUTABLE}
    ARGS --proto_path=${CMAKE_SOURCE_DIR}/proto
         --cpp_out=${GENERATED_DIR}
         --grpc_out=${GENERATED_DIR}
         --plugin=protoc-gen-grpc=${GRPC_CPP_PLUGIN_EXECUTABLE}
         ${PROTO_FILE}
    DEPENDS ${PROTO_FILE}
    COMMENT "Generating gRPC code from blog_service.proto"
)

add_library(blog_proto STATIC ${PROTO_SRCS} ${GRPC_SRCS})
target_include_directories(blog_proto PUBLIC ${GENERATED_DIR})
target_link_libraries(blog_proto PUBLIC PkgConfig::GRPCPP PkgConfig::PROTOBUF)

add_library(blog_api STATIC blog_service_impl.cpp)
target_include_directories(blog_api PUBLIC ${CMAKE_SOURCE_DIR}/include)
target_link_libraries(blog_api PUBLIC blog_proto blog_db blog_auth)

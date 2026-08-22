#include <iostream>
#include <memory>
#include <string>
#include <cstdlib>
#include <grpcpp/grpcpp.h>

#include "blog/db/mongo_client.hpp"
#include "blog/db/post_repository.hpp"
#include "blog/api/blog_service_impl.hpp"

int main() {
    blog::db::MongoClient mongo;
    blog::db::PostRepository posts(mongo);
    blog::api::BlogServiceImpl service(posts);

    std::string port = "50051";
    if (const char* env_port = std::getenv("BLOG_SERVER_PORT")) {
        port = env_port;
    }
    std::string server_address = "0.0.0.0:" + port;

    grpc::ServerBuilder builder;
    builder.AddListeningPort(server_address, grpc::InsecureServerCredentials());
    builder.RegisterService(&service);

    std::unique_ptr<grpc::Server> server(builder.BuildAndStart());
    std::cout << "blog_server (gRPC) listening on " << server_address << "\n";
    server->Wait();

    return 0;
}

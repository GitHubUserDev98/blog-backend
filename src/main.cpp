#include <iostream>
#include <memory>
#include <string>
#include <cstdlib>
#include <grpcpp/grpcpp.h>

#include "blog/db/mongo_client.hpp"
#include "blog/db/post_repository.hpp"
#include "blog/db/user_repository.hpp"
#include "blog/api/blog_service_impl.hpp"
#include "blog/api/file_utils.hpp"

int main() {
    blog::db::MongoClient mongo;
    blog::db::PostRepository posts(mongo);
    blog::db::UserRepository users(mongo);

    const char* secret_env = std::getenv("JWT_SECRET");
    if (!secret_env) {
        std::cerr << "JWT_SECRET environment variable not set.\n";
        return 1;
    }

    blog::api::BlogServiceImpl service(posts, users, secret_env);

    std::string port = "50051";
    if (const char* env_port = std::getenv("BLOG_SERVER_PORT")) {
        port = env_port;
    }
    std::string server_address = "0.0.0.0:" + port;

    std::string key = blog::api::read_file("config/certs/key.pem");
    std::string cert = blog::api::read_file("config/certs/cert.pem");

    grpc::SslServerCredentialsOptions::PemKeyCertPair key_cert_pair = {key, cert};
    grpc::SslServerCredentialsOptions ssl_options;
    ssl_options.pem_key_cert_pairs.push_back(key_cert_pair);
    std::shared_ptr<grpc::ServerCredentials> creds = grpc::SslServerCredentials(ssl_options);

    grpc::ServerBuilder builder;
    builder.AddListeningPort(server_address, creds);
    builder.RegisterService(&service);

    std::unique_ptr<grpc::Server> server(builder.BuildAndStart());
    std::cout << "blog_server (gRPC, TLS) listening on " << server_address << "\n";
    server->Wait();

    return 0;
}

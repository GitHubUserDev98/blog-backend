#pragma once
#include "blog_service.grpc.pb.h"
#include "blog/db/post_repository.hpp"
#include "blog/db/user_repository.hpp"
#include <optional>
#include <string>

namespace blog::api {

class BlogServiceImpl final : public blog::BlogService::Service {
public:
    BlogServiceImpl(blog::db::PostRepository& posts, blog::db::UserRepository& users,
                     std::string jwt_secret);

    grpc::Status Login(grpc::ServerContext* context, const blog::LoginRequest* request,
                        blog::LoginResponse* response) override;

    grpc::Status AddPost(grpc::ServerContext* context, const blog::Post* post,
                          blog::PostResponse* response) override;

    grpc::Status GetPost(grpc::ServerContext* context, const blog::PostId* request,
                          blog::FullPostResponse* response) override;

    grpc::Status UpdatePost(grpc::ServerContext* context, const blog::Post* post,
                             blog::PostResponse* response) override;

    grpc::Status DeletePost(grpc::ServerContext* context, const blog::PostId* request,
                             blog::PostResponse* response) override;

private:
    std::optional<std::string> authenticate(grpc::ServerContext* context);

    blog::db::PostRepository& posts_;
    blog::db::UserRepository& users_;
    std::string jwt_secret_;
};

} // namespace blog::api

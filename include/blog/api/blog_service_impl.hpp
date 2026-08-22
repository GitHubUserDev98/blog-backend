#pragma once
#include "blog_service.grpc.pb.h"
#include "blog/db/post_repository.hpp"

namespace blog::api {

class BlogServiceImpl final : public blog::BlogService::Service {
public:
    explicit BlogServiceImpl(blog::db::PostRepository& repo);

    grpc::Status AddPost(grpc::ServerContext* context, const blog::Post* post,
                          blog::PostResponse* response) override;

    grpc::Status GetPost(grpc::ServerContext* context, const blog::PostId* request,
                          blog::FullPostResponse* response) override;

    grpc::Status UpdatePost(grpc::ServerContext* context, const blog::Post* post,
                             blog::PostResponse* response) override;

    grpc::Status DeletePost(grpc::ServerContext* context, const blog::PostId* request,
                             blog::PostResponse* response) override;

private:
    blog::db::PostRepository& repo_;
};

} // namespace blog::api

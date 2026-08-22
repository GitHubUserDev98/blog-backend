#include "blog/api/blog_service_impl.hpp"

namespace blog::api {

BlogServiceImpl::BlogServiceImpl(blog::db::PostRepository& repo) : repo_(repo) {}

grpc::Status BlogServiceImpl::AddPost(grpc::ServerContext*, const blog::Post* post,
                                       blog::PostResponse* response) {
    blog::db::Post new_post{"", post->username(), post->title(), post->content()};
    std::string id = repo_.create(new_post);
    response->set_id(id);
    return grpc::Status::OK;
}

grpc::Status BlogServiceImpl::GetPost(grpc::ServerContext*, const blog::PostId* request,
                                       blog::FullPostResponse* response) {
    auto found = repo_.find_by_id(request->id());
    if (!found) {
        return grpc::Status(grpc::StatusCode::NOT_FOUND, "Post not found");
    }

    blog::Post* post = response->mutable_post();
    post->set_id(found->id);
    post->set_username(found->username);
    post->set_title(found->title);
    post->set_content(found->content);
    return grpc::Status::OK;
}

grpc::Status BlogServiceImpl::UpdatePost(grpc::ServerContext*, const blog::Post* post,
                                          blog::PostResponse* response) {
    bool updated = repo_.update(post->id(), post->title(), post->content());
    if (!updated) {
        return grpc::Status(grpc::StatusCode::NOT_FOUND, "Post not found");
    }
    response->set_id(post->id());
    return grpc::Status::OK;
}

grpc::Status BlogServiceImpl::DeletePost(grpc::ServerContext*, const blog::PostId* request,
                                          blog::PostResponse* response) {
    bool deleted = repo_.remove(request->id());
    if (!deleted) {
        return grpc::Status(grpc::StatusCode::NOT_FOUND, "Post not found");
    }
    response->set_id(request->id());
    return grpc::Status::OK;
}

} // namespace blog::api

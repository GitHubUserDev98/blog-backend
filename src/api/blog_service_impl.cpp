#include "blog/api/blog_service_impl.hpp"
#include <iostream>
#include <exception>

namespace blog::api {

BlogServiceImpl::BlogServiceImpl(blog::db::PostRepository& repo) : repo_(repo) {}

grpc::Status BlogServiceImpl::AddPost(grpc::ServerContext*, const blog::Post* post,
                                       blog::PostResponse* response) {
    try {
        blog::db::Post new_post{"", post->username(), post->title(), post->content()};
        std::string id = repo_.create(new_post);
        response->set_id(id);
        return grpc::Status::OK;
    } catch (const std::exception& e) {
        std::cerr << "[AddPost] Exception: " << e.what() << "\n";
        return grpc::Status(grpc::StatusCode::INTERNAL, e.what());
    }
}

grpc::Status BlogServiceImpl::GetPost(grpc::ServerContext*, const blog::PostId* request,
                                       blog::FullPostResponse* response) {
    try {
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
    } catch (const std::exception& e) {
        std::cerr << "[GetPost] Exception: " << e.what() << "\n";
        return grpc::Status(grpc::StatusCode::INTERNAL, e.what());
    }
}

grpc::Status BlogServiceImpl::UpdatePost(grpc::ServerContext*, const blog::Post* post,
                                          blog::PostResponse* response) {
    try {
        bool updated = repo_.update(post->id(), post->title(), post->content());
        if (!updated) {
            return grpc::Status(grpc::StatusCode::NOT_FOUND, "Post not found");
        }
        response->set_id(post->id());
        return grpc::Status::OK;
    } catch (const std::exception& e) {
        std::cerr << "[UpdatePost] Exception: " << e.what() << "\n";
        return grpc::Status(grpc::StatusCode::INTERNAL, e.what());
    }
}

grpc::Status BlogServiceImpl::DeletePost(grpc::ServerContext*, const blog::PostId* request,
                                          blog::PostResponse* response) {
    try {
        bool deleted = repo_.remove(request->id());
        if (!deleted) {
            return grpc::Status(grpc::StatusCode::NOT_FOUND, "Post not found");
        }
        response->set_id(request->id());
        return grpc::Status::OK;
    } catch (const std::exception& e) {
        std::cerr << "[DeletePost] Exception: " << e.what() << "\n";
        return grpc::Status(grpc::StatusCode::INTERNAL, e.what());
    }
}

} // namespace blog::api

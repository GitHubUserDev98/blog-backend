#include "blog/api/blog_service_impl.hpp"
#include "blog/auth/jwt.hpp"
#include <iostream>

namespace blog::api {

BlogServiceImpl::BlogServiceImpl(blog::db::PostRepository& posts, blog::db::UserRepository& users,
                                  std::string jwt_secret)
    : posts_(posts), users_(users), jwt_secret_(std::move(jwt_secret)) {}

std::optional<std::string> BlogServiceImpl::authenticate(grpc::ServerContext* context) {
    auto metadata = context->client_metadata();
    auto it = metadata.find("authorization");
    if (it == metadata.end()) {
        return std::nullopt;
    }
    std::string value(it->second.data(), it->second.size());
    const std::string prefix = "Bearer ";
    if (value.rfind(prefix, 0) != 0) {
        return std::nullopt;
    }
    return blog::auth::verify_token(value.substr(prefix.size()), jwt_secret_);
}

grpc::Status BlogServiceImpl::Login(grpc::ServerContext*, const blog::LoginRequest* request,
                                     blog::LoginResponse* response) {
    try {
        auto user = users_.find_by_username(request->username());
        // NOTE: comparing plaintext here — Chapter 5 never added password hashing.
        // A real system must hash (bcrypt/argon2) before storing or comparing passwords.
        if (!user || user->password_hash != request->password()) {
            return grpc::Status(grpc::StatusCode::UNAUTHENTICATED, "Invalid username or password");
        }
        response->set_token(blog::auth::create_token(user->username, jwt_secret_, 3600));
        return grpc::Status::OK;
    } catch (const std::exception& e) {
        std::cerr << "[Login] Exception: " << e.what() << "\n";
        return grpc::Status(grpc::StatusCode::INTERNAL, e.what());
    }
}

grpc::Status BlogServiceImpl::AddPost(grpc::ServerContext* context, const blog::Post* post,
                                       blog::PostResponse* response) {
    if (!authenticate(context)) {
        return grpc::Status(grpc::StatusCode::UNAUTHENTICATED, "Missing or invalid token");
    }
    try {
        blog::db::Post new_post{"", post->username(), post->title(), post->content()};
        response->set_id(posts_.create(new_post));
        return grpc::Status::OK;
    } catch (const std::exception& e) {
        std::cerr << "[AddPost] Exception: " << e.what() << "\n";
        return grpc::Status(grpc::StatusCode::INTERNAL, e.what());
    }
}

grpc::Status BlogServiceImpl::GetPost(grpc::ServerContext*, const blog::PostId* request,
                                       blog::FullPostResponse* response) {
    // Deliberately public — reads don't require login, mirroring the book's reader/writer split.
    try {
        auto found = posts_.find_by_id(request->id());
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

grpc::Status BlogServiceImpl::UpdatePost(grpc::ServerContext* context, const blog::Post* post,
                                          blog::PostResponse* response) {
    if (!authenticate(context)) {
        return grpc::Status(grpc::StatusCode::UNAUTHENTICATED, "Missing or invalid token");
    }
    try {
        if (!posts_.update(post->id(), post->title(), post->content())) {
            return grpc::Status(grpc::StatusCode::NOT_FOUND, "Post not found");
        }
        response->set_id(post->id());
        return grpc::Status::OK;
    } catch (const std::exception& e) {
        std::cerr << "[UpdatePost] Exception: " << e.what() << "\n";
        return grpc::Status(grpc::StatusCode::INTERNAL, e.what());
    }
}

grpc::Status BlogServiceImpl::DeletePost(grpc::ServerContext* context, const blog::PostId* request,
                                          blog::PostResponse* response) {
    if (!authenticate(context)) {
        return grpc::Status(grpc::StatusCode::UNAUTHENTICATED, "Missing or invalid token");
    }
    try {
        if (!posts_.remove(request->id())) {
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

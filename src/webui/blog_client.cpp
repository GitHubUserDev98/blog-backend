#include "blog/webui/blog_client.hpp"
#include <grpcpp/grpcpp.h>

namespace blog::webui {

BlogClient::BlogClient(const std::string& server_address, const std::string& root_cert_pem) {
    grpc::SslCredentialsOptions ssl_opts;
    ssl_opts.pem_root_certs = root_cert_pem;
    auto channel = grpc::CreateChannel(server_address, grpc::SslCredentials(ssl_opts));
    stub_ = blog::BlogService::NewStub(channel);
}

std::optional<std::string> BlogClient::login(const std::string& username, const std::string& password) {
    blog::LoginRequest request; request.set_username(username); request.set_password(password);
    blog::LoginResponse response;
    grpc::ClientContext context;
    if (!stub_->Login(&context, request, &response).ok()) return std::nullopt;
    return response.token();
}

std::optional<std::string> BlogClient::add_post(const std::string& token, const std::string& username,
                                                 const std::string& title, const std::string& content) {
    blog::Post request; request.set_username(username); request.set_title(title); request.set_content(content);
    blog::PostResponse response;
    grpc::ClientContext context;
    context.AddMetadata("authorization", "Bearer " + token);
    if (!stub_->AddPost(&context, request, &response).ok()) return std::nullopt;
    return response.id();
}

std::optional<PostData> BlogClient::get_post(const std::string& id) {
    blog::PostId request; request.set_id(id);
    blog::FullPostResponse response;
    grpc::ClientContext context;
    if (!stub_->GetPost(&context, request, &response).ok()) return std::nullopt;
    return PostData{response.post().id(), response.post().username(),
                     response.post().title(), response.post().content()};
}

bool BlogClient::update_post(const std::string& token, const std::string& id,
                              const std::string& title, const std::string& content) {
    blog::Post request; request.set_id(id); request.set_title(title); request.set_content(content);
    blog::PostResponse response;
    grpc::ClientContext context;
    context.AddMetadata("authorization", "Bearer " + token);
    return stub_->UpdatePost(&context, request, &response).ok();
}

bool BlogClient::delete_post(const std::string& token, const std::string& id) {
    blog::PostId request; request.set_id(id);
    blog::PostResponse response;
    grpc::ClientContext context;
    context.AddMetadata("authorization", "Bearer " + token);
    return stub_->DeletePost(&context, request, &response).ok();
}

} // namespace blog::webui

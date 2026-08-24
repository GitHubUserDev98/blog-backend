#pragma once
#include <string>
#include <optional>
#include <memory>
#include "blog_service.grpc.pb.h"

namespace blog::webui {

struct PostData {
    std::string id, username, title, content;
};

class BlogClient {
public:
    BlogClient(const std::string& server_address, const std::string& root_cert_pem);

    std::optional<std::string> login(const std::string& username, const std::string& password);
    std::optional<std::string> add_post(const std::string& token, const std::string& username,
                                         const std::string& title, const std::string& content);
    std::optional<PostData> get_post(const std::string& id);
    bool update_post(const std::string& token, const std::string& id,
                      const std::string& title, const std::string& content);
    bool delete_post(const std::string& token, const std::string& id);

private:
    std::unique_ptr<blog::BlogService::Stub> stub_;
};

} // namespace blog::webui

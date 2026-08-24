#include <httplib.h>
#include <nlohmann/json.hpp>
#include <iostream>
#include <fstream>
#include <sstream>
#include <cstdlib>
#include "blog/webui/blog_client.hpp"

using json = nlohmann::json;

static std::string read_file(const std::string& path) {
    std::ifstream f(path);
    std::stringstream ss;
    ss << f.rdbuf();
    return ss.str();
}

static std::string bearer_token(const httplib::Request& req) {
    std::string auth = req.get_header_value("Authorization");
    const std::string prefix = "Bearer ";
    if (auth.rfind(prefix, 0) != 0) return "";
    return auth.substr(prefix.size());
}

int main() {
    std::string host = std::getenv("BLOG_BACKEND_HOST") ? std::getenv("BLOG_BACKEND_HOST") : "localhost";
    std::string port = std::getenv("BLOG_BACKEND_PORT") ? std::getenv("BLOG_BACKEND_PORT") : "50051";
    blog::webui::BlogClient client(host + ":" + port, read_file("config/certs/cert.pem"));

    httplib::Server svr;
    svr.set_mount_point("/", "./public");

    svr.Post("/api/login", [&](const httplib::Request& req, httplib::Response& res) {
        try {
            auto body = json::parse(req.body);
            auto token = client.login(body.at("username"), body.at("password"));
            if (!token) { res.status = 401; res.set_content(json{{"error","Invalid credentials"}}.dump(), "application/json"); return; }
            res.set_content(json{{"token", *token}}.dump(), "application/json");
        } catch (const std::exception& e) {
            res.status = 400; res.set_content(json{{"error", e.what()}}.dump(), "application/json");
        }
    });

    svr.Post("/api/posts", [&](const httplib::Request& req, httplib::Response& res) {
        try {
            std::string token = bearer_token(req);
            if (token.empty()) { res.status = 401; res.set_content(json{{"error","Missing token"}}.dump(), "application/json"); return; }
            auto body = json::parse(req.body);
            auto id = client.add_post(token, body.at("username"), body.at("title"), body.at("content"));
            if (!id) { res.status = 401; res.set_content(json{{"error","Request failed"}}.dump(), "application/json"); return; }
            res.set_content(json{{"id", *id}}.dump(), "application/json");
        } catch (const std::exception& e) {
            res.status = 400; res.set_content(json{{"error", e.what()}}.dump(), "application/json");
        }
    });

    svr.Get(R"(/api/posts/([a-zA-Z0-9]+))", [&](const httplib::Request& req, httplib::Response& res) {
        auto post = client.get_post(req.matches[1]);
        if (!post) { res.status = 404; res.set_content(json{{"error","Not found"}}.dump(), "application/json"); return; }
        res.set_content(json{{"id",post->id},{"username",post->username},{"title",post->title},{"content",post->content}}.dump(), "application/json");
    });

    svr.Put(R"(/api/posts/([a-zA-Z0-9]+))", [&](const httplib::Request& req, httplib::Response& res) {
        try {
            std::string token = bearer_token(req);
            if (token.empty()) { res.status = 401; res.set_content(json{{"error","Missing token"}}.dump(), "application/json"); return; }
            auto body = json::parse(req.body);
            bool ok = client.update_post(token, req.matches[1], body.at("title"), body.at("content"));
            res.status = ok ? 200 : 400;
            res.set_content(json{{"id", req.matches[1].str()}}.dump(), "application/json");
        } catch (const std::exception& e) {
            res.status = 400; res.set_content(json{{"error", e.what()}}.dump(), "application/json");
        }
    });

    svr.Delete(R"(/api/posts/([a-zA-Z0-9]+))", [&](const httplib::Request& req, httplib::Response& res) {
        std::string token = bearer_token(req);
        if (token.empty()) { res.status = 401; res.set_content(json{{"error","Missing token"}}.dump(), "application/json"); return; }
        bool ok = client.delete_post(token, req.matches[1]);
        res.status = ok ? 200 : 400;
        res.set_content(json{{"id", req.matches[1].str()}}.dump(), "application/json");
    });

    std::cout << "blog_webui listening on http://0.0.0.0:8090\n";
    svr.listen("0.0.0.0", 8090);
    return 0;
}

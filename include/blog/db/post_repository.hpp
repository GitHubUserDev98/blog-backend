#pragma once

#include <string>
#include <optional>
#include <mongocxx/collection.hpp>
#include "blog/db/mongo_client.hpp"
#include "blog/cache/lru_cache.hpp"

namespace blog::db {

struct Post {
    std::string id;
    std::string username;
    std::string title;
    std::string content;
};

class PostRepository {
public:
    explicit PostRepository(MongoClient& client, const std::string& db_name = "blog_backend");

    std::string create(const Post& post);
    std::optional<Post> find_by_id(const std::string& id);
    bool update(const std::string& id, const std::string& title, const std::string& content);
    bool remove(const std::string& id);
    void print_post_count_by_user();

private:
    mongocxx::collection collection_;
    blog::cache::LRUCache<std::string, Post> cache_{100};   // capacity: 100 posts
};

} // namespace blog::db

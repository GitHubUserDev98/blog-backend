#include "blog/db/post_repository.hpp"
#include <bsoncxx/builder/stream/document.hpp>
#include <bsoncxx/json.hpp>
#include <bsoncxx/oid.hpp>
#include <bsoncxx/exception/exception.hpp>
#include <iostream>

using bsoncxx::builder::stream::document;
using bsoncxx::builder::stream::open_document;
using bsoncxx::builder::stream::close_document;

namespace blog::db {

PostRepository::PostRepository(MongoClient& client, const std::string& db_name)
    : collection_(client.get_collection(db_name, "posts")) {}

std::string PostRepository::create(const Post& post) {
    document doc{};
    doc << "username" << post.username
        << "title" << post.title
        << "content" << post.content;

    auto result = collection_.insert_one(doc.view());
    std::string id = result->inserted_id().get_oid().value.to_string();

    Post cached = post;
    cached.id = id;
    cache_.put(id, cached);   // populate cache immediately — no reason to wait for a future GetPost

    return id;
}

std::optional<Post> PostRepository::find_by_id(const std::string& id) {
    if (auto cached = cache_.get(id)) {
        std::cout << "[cache] HIT for post " << id << "\n";
        return cached;
    }
    std::cout << "[cache] MISS for post " << id << " — querying MongoDB\n";

    bsoncxx::oid oid;
    try {
        oid = bsoncxx::oid{id};
    } catch (const bsoncxx::exception&) {
        return std::nullopt;
    }

    document filter{};
    filter << "_id" << oid;

    auto result = collection_.find_one(filter.view());
    if (!result) {
        return std::nullopt;
    }

    auto view = result->view();
    Post post;
    post.id = oid.to_string();
    post.username = std::string(view["username"].get_string().value);
    post.title = std::string(view["title"].get_string().value);
    post.content = std::string(view["content"].get_string().value);

    cache_.put(post.id, post);   // cache-aside: populate on miss
    return post;
}

bool PostRepository::update(const std::string& id, const std::string& title, const std::string& content) {
    bsoncxx::oid oid;
    try {
        oid = bsoncxx::oid{id};
    } catch (const bsoncxx::exception&) {
        return false;
    }

    document filter{};
    filter << "_id" << oid;

    document update_doc{};
    update_doc << "$set" << open_document
               << "title" << title
               << "content" << content
               << close_document;

    auto result = collection_.update_one(filter.view(), update_doc.view());
    bool modified = result && result->modified_count() > 0;

    if (modified) {
        cache_.invalidate(id);   // stale cache entry — this is the "Cache Invalidation" lesson, in practice
    }
    return modified;
}

bool PostRepository::remove(const std::string& id) {
    bsoncxx::oid oid;
    try {
        oid = bsoncxx::oid{id};
    } catch (const bsoncxx::exception&) {
        return false;
    }

    document filter{};
    filter << "_id" << oid;

    auto result = collection_.delete_one(filter.view());
    bool deleted = result && result->deleted_count() > 0;

    if (deleted) {
        cache_.invalidate(id);
    }
    return deleted;
}

void PostRepository::print_post_count_by_user() {
    document group_stage{};
    group_stage << "$group" << open_document
                << "_id" << "$username"
                << "count" << open_document
                    << "$sum" << 1
                << close_document
                << close_document;

    mongocxx::pipeline p{};
    p.group(group_stage.view()["$group"].get_document().view());

    auto cursor = collection_.aggregate(p, mongocxx::options::aggregate{});
    for (auto doc : cursor) {
        std::cout << bsoncxx::to_json(doc) << "\n";
    }
}

} // namespace blog::db

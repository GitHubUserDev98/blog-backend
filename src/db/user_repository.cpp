#include "blog/db/user_repository.hpp"
#include <bsoncxx/builder/stream/document.hpp>

using bsoncxx::builder::stream::document;
using bsoncxx::builder::stream::open_document;
using bsoncxx::builder::stream::close_document;

namespace blog::db {

UserRepository::UserRepository(MongoClient& client)
    : collection_(client.get_collection("blog_backend", "users")) {}

void UserRepository::create(const User& user) {
    document doc{};
    doc << "username" << user.username
        << "email" << user.email
        << "password_hash" << user.password_hash;
    collection_.insert_one(doc.view());
}

std::optional<User> UserRepository::find_by_username(const std::string& username) {
    document filter{};
    filter << "username" << username;

    auto result = collection_.find_one(filter.view());
    if (!result) {
        return std::nullopt;
    }

    auto view = result->view();
    User user;
    user.username = std::string(view["username"].get_string().value);
    user.email = std::string(view["email"].get_string().value);
    user.password_hash = std::string(view["password_hash"].get_string().value);
    return user;
}

void UserRepository::update_email(const std::string& username, const std::string& new_email) {
    document filter{};
    filter << "username" << username;

    document update{};
    update << "$set" << open_document
           << "email" << new_email
           << close_document;

    collection_.update_one(filter.view(), update.view());
}

void UserRepository::remove(const std::string& username) {
    document filter{};
    filter << "username" << username;
    collection_.delete_one(filter.view());
}

void UserRepository::ensure_indexes() {
    // Equivalent to: db.users.createIndex({ username: 1 }, { unique: true })
    document index_keys{};
    index_keys << "username" << 1;

    mongocxx::options::index index_options{};
    index_options.unique(true);   // enforced uniqueness, one improvement over the book's example

    collection_.create_index(index_keys.view(), index_options);
}

} // namespace blog::db

#pragma once

#include <string>
#include <optional>
#include <mongocxx/collection.hpp>
#include "blog/db/mongo_client.hpp"

namespace blog::db {

struct User {
    std::string username;
    std::string email;
    std::string password_hash;
};

class UserRepository {
public:
    explicit UserRepository(MongoClient& client);

    void create(const User& user);
    std::optional<User> find_by_username(const std::string& username);
    void update_email(const std::string& username, const std::string& new_email);
    void ensure_indexes();
    void remove(const std::string& username);

private:
    mongocxx::collection collection_;
};

} // namespace blog::db

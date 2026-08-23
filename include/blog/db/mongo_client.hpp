#pragma once

#include <string>
#include <mongocxx/client.hpp>
#include <mongocxx/instance.hpp>
#include <mongocxx/uri.hpp>

namespace blog::db {

class MongoClient {
public:
    explicit MongoClient(const std::string& uri = default_uri());

    mongocxx::collection get_collection(const std::string& db_name,
                                         const std::string& collection_name);

private:
    static std::string default_uri();

    mongocxx::instance instance_{};
    mongocxx::client client_;
};

} // namespace blog::db

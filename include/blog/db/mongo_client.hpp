#pragma once

#include <string>
#include <mongocxx/client.hpp>
#include <mongocxx/instance.hpp>
#include <mongocxx/uri.hpp>

namespace blog::db {

class MongoClient {
public:
    explicit MongoClient(const std::string& uri = "mongodb://localhost:27017");

    mongocxx::collection get_collection(const std::string& db_name,
                                         const std::string& collection_name);

private:
    // Declared BEFORE client_ on purpose 
    /*
        * The mongocxx::instance must be created before any mongocxx::client objects.
        * This is because the instance manages the underlying MongoDB C driver, and it
        * needs to be initialized before any clients are created. If the instance is
        * destroyed before the client, it can lead to undefined behavior or crashes.
    */
    mongocxx::instance instance_{};
    mongocxx::client client_;
};

} // namespace blog::db

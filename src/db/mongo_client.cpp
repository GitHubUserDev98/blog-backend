#include "blog/db/mongo_client.hpp"
#include <cstdlib>
#include <stdexcept>

namespace blog::db {

std::string MongoClient::default_uri() {
    if (const char* env_uri = std::getenv("MONGO_URI")) {
        return env_uri;
    }
    throw std::runtime_error(
        "MONGO_URI environment variable not set. "
        "Expected format: mongodb://blog_app:<password>@localhost:27017/blog_backend"
    );
}

MongoClient::MongoClient(const std::string& uri)
    : client_(mongocxx::uri{uri}) {}

mongocxx::collection MongoClient::get_collection(const std::string& db_name,
                                                  const std::string& collection_name) {
    return client_[db_name][collection_name];
}

} // namespace blog::db

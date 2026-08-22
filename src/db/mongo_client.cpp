#include "blog/db/mongo_client.hpp"

namespace blog::db {

MongoClient::MongoClient(const std::string& uri)
    : client_(mongocxx::uri{uri}) {}

mongocxx::collection MongoClient::get_collection(const std::string& db_name,
                                                  const std::string& collection_name) {
    return client_[db_name][collection_name];
}

} // namespace blog::db

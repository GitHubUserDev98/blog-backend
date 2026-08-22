#include <gtest/gtest.h>
#include <memory>
#include "blog/db/mongo_client.hpp"
#include "blog/db/post_repository.hpp"

namespace {

blog::db::MongoClient& test_mongo_client() {
    static blog::db::MongoClient client;   // constructed exactly once, shared by every test below
    return client;
}

} // namespace

class PostRepositoryTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Separate test database — real integration test, but never touches your real blog_backend data
        repo_ = std::make_unique<blog::db::PostRepository>(test_mongo_client(), "blog_backend_test");
    }

    void TearDown() override {
        if (!created_id_.empty()) {
            repo_->remove(created_id_);   // leave no residue for the next test run
        }
    }

    std::unique_ptr<blog::db::PostRepository> repo_;
    std::string created_id_;
};

TEST_F(PostRepositoryTest, CreateAndFindById) {
    blog::db::Post post{"", "test_user", "Integration Test Post", "Some content"};
    created_id_ = repo_->create(post);
    ASSERT_FALSE(created_id_.empty());

    auto found = repo_->find_by_id(created_id_);
    ASSERT_TRUE(found.has_value());
    EXPECT_EQ(found->username, "test_user");
    EXPECT_EQ(found->title, "Integration Test Post");
    EXPECT_EQ(found->content, "Some content");
}

TEST_F(PostRepositoryTest, UpdateChangesTitleAndContent) {
    blog::db::Post post{"", "test_user", "Original Title", "Original Content"};
    created_id_ = repo_->create(post);

    EXPECT_TRUE(repo_->update(created_id_, "New Title", "New Content"));

    auto found = repo_->find_by_id(created_id_);
    ASSERT_TRUE(found.has_value());
    EXPECT_EQ(found->title, "New Title");
    EXPECT_EQ(found->content, "New Content");
}

TEST_F(PostRepositoryTest, RemoveDeletesPost) {
    blog::db::Post post{"", "test_user", "To Be Deleted", "Content"};
    std::string id = repo_->create(post);

    EXPECT_TRUE(repo_->remove(id));
    EXPECT_FALSE(repo_->find_by_id(id).has_value());

    created_id_.clear();   // already removed — don't let TearDown try again
}

TEST_F(PostRepositoryTest, FindByIdReturnsNulloptForMissingPost) {
    EXPECT_FALSE(repo_->find_by_id("000000000000000000000000").has_value());
}

TEST_F(PostRepositoryTest, UpdateReturnsFalseForMissingPost) {
    EXPECT_FALSE(repo_->update("000000000000000000000000", "Title", "Content"));
}

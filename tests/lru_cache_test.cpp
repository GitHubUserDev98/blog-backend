#include <gtest/gtest.h>
#include "blog/cache/lru_cache.hpp"

using blog::cache::LRUCache;

TEST(LRUCacheTest, MissOnEmptyCache) {
    LRUCache<std::string, int> cache(2);
    EXPECT_EQ(cache.get("missing"), std::nullopt);
}

TEST(LRUCacheTest, PutThenGetReturnsValue) {
    LRUCache<std::string, int> cache(2);
    cache.put("a", 1);
    ASSERT_TRUE(cache.get("a").has_value());
    EXPECT_EQ(cache.get("a").value(), 1);
}

TEST(LRUCacheTest, EvictsLeastRecentlyUsedWhenFull) {
    LRUCache<std::string, int> cache(2);
    cache.put("a", 1);
    cache.put("b", 2);
    cache.put("c", 3);   // capacity is 2, so this should evict "a" (least recently used)

    EXPECT_EQ(cache.get("a"), std::nullopt);   // evicted
    EXPECT_EQ(cache.get("b").value(), 2);
    EXPECT_EQ(cache.get("c").value(), 3);
}

TEST(LRUCacheTest, GetRefreshesRecency) {
    LRUCache<std::string, int> cache(2);
    cache.put("a", 1);
    cache.put("b", 2);
    cache.get("a");        // touching "a" makes it recently-used again
    cache.put("c", 3);     // should now evict "b" instead of "a"

    EXPECT_EQ(cache.get("b"), std::nullopt);   // evicted, not "a"
    EXPECT_EQ(cache.get("a").value(), 1);
    EXPECT_EQ(cache.get("c").value(), 3);
}

TEST(LRUCacheTest, InvalidateRemovesEntry) {
    LRUCache<std::string, int> cache(2);
    cache.put("a", 1);
    cache.invalidate("a");
    EXPECT_EQ(cache.get("a"), std::nullopt);
}

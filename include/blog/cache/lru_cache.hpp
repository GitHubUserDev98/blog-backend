#pragma once

#include <unordered_map>
#include <list>
#include <optional>
#include <utility>

namespace blog::cache {

template <typename Key, typename Value>
class LRUCache {
public:
    explicit LRUCache(size_t capacity) : capacity_(capacity) {}

    std::optional<Value> get(const Key& key) {
        auto it = index_.find(key);
        if (it == index_.end()) {
            return std::nullopt;   // cache miss
        }
        touch(it->second);
        return it->second->second;
    }

    void put(const Key& key, const Value& value) {
        auto it = index_.find(key);
        if (it != index_.end()) {
            it->second->second = value;
            touch(it->second);
            return;
        }
        if (items_.size() >= capacity_) {
            index_.erase(items_.back().first);
            items_.pop_back();
        }
        items_.emplace_front(key, value);
        index_[key] = items_.begin();
    }

    void invalidate(const Key& key) {
        auto it = index_.find(key);
        if (it != index_.end()) {
            items_.erase(it->second);
            index_.erase(it);
        }
    }

    size_t size() const { return items_.size(); }

private:
    using Entry = std::pair<Key, Value>;
    using EntryList = std::list<Entry>;

    void touch(typename EntryList::iterator it) {
        items_.splice(items_.begin(), items_, it);   // O(1) move-to-front
    }

    size_t capacity_;
    EntryList items_;                                    // front = most recently used
    std::unordered_map<Key, typename EntryList::iterator> index_;
};

} // namespace blog::cache

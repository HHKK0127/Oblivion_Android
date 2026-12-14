#pragma once

// Byte-budgeted LRU bookkeeping for decoded book <IMG> textures (#273).
//
// A book can reference 27 images and the largest shipped DDS is 2048x1024,
// i.e. 8 MB decoded, so an unbounded cache would hold ~200 MB for one book.
// The GL textures themselves live in UIBookReader; this class only decides
// which keys to drop, which keeps the policy testable without a GL context.

#include <cstddef>
#include <cstdint>
#include <map>
#include <string>
#include <unordered_map>
#include <vector>

namespace oblivion {

class BookImageCache {
public:
    static constexpr std::size_t kDefaultBudget = 64u * 1024u * 1024u;

    explicit BookImageCache(std::size_t budget = kDefaultBudget) : budget_(budget) {}

    /// Records `bytes` under `key` and returns the keys evicted, oldest first.
    /// A key already present is replaced (its old bytes are dropped first).
    std::vector<std::string> insert(const std::string& key, std::size_t bytes) {
        erase(key);
        bytesByKey_[key] = bytes;
        clockByKey_[key] = ++clock_;
        order_[clockByKey_[key]] = key;
        bytes_ += bytes;
        std::vector<std::string> evicted;
        while (bytes_ > budget_ && order_.size() > 1) {
            const auto oldest = order_.begin();
            evicted.push_back(oldest->second);
            erase(oldest->second);
        }
        return evicted;
    }

    /// Marks `key` as most recently used. Unknown keys are ignored.
    void touch(const std::string& key) {
        const auto it = clockByKey_.find(key);
        if (it == clockByKey_.end()) {
            return;
        }
        order_.erase(it->second);
        it->second = ++clock_;
        order_[it->second] = key;
    }

    bool erase(const std::string& key) {
        const auto bytes = bytesByKey_.find(key);
        if (bytes == bytesByKey_.end()) {
            return false;
        }
        bytes_ -= bytes->second;
        bytesByKey_.erase(bytes);
        const auto clock = clockByKey_.find(key);
        if (clock != clockByKey_.end()) {
            order_.erase(clock->second);
            clockByKey_.erase(clock);
        }
        return true;
    }

    void clear() {
        bytesByKey_.clear();
        clockByKey_.clear();
        order_.clear();
        bytes_ = 0;
    }

    bool contains(const std::string& key) const { return bytesByKey_.count(key) != 0; }
    std::size_t size() const { return bytesByKey_.size(); }
    std::size_t bytes() const { return bytes_; }
    std::size_t budget() const { return budget_; }

private:
    std::unordered_map<std::string, std::size_t> bytesByKey_;
    std::unordered_map<std::string, std::uint64_t> clockByKey_;
    std::map<std::uint64_t, std::string> order_;
    std::size_t bytes_ = 0;
    std::size_t budget_ = kDefaultBudget;
    std::uint64_t clock_ = 0;
};

}  // namespace oblivion

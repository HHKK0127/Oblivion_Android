// Book <IMG> texture cache policy (#273).
//
// The cache only decides which textures to drop; the GL handles stay in
// UIBookReader. These tests pin the policy: byte budget, oldest-first eviction,
// LRU touch, and the "never evict the entry being inserted" guard.

#include "book_image_cache_tests.h"

#include "../ui/book_image_cache.h"

#include <string>
#include <vector>

bool BookImageCacheTests::runAllTests() {
    using oblivion::BookImageCache;

    // 1. Entries accumulate until the budget, then the oldest goes.
    {
        BookImageCache cache(100);
        record("insert under budget evicts nothing", cache.insert("a", 60).empty());
        const auto evicted = cache.insert("b", 50);
        record("over budget evicts the oldest",
               evicted.size() == 1 && evicted[0] == "a" && cache.bytes() == 50 &&
                   !cache.contains("a") && cache.contains("b"));
    }

    // 2. touch moves the key to the young end.
    {
        BookImageCache cache(100);
        cache.insert("a", 40);
        cache.insert("b", 40);
        cache.touch("a");
        const auto evicted = cache.insert("c", 40);
        record("touch protects a key from eviction",
               evicted.size() == 1 && evicted[0] == "b" && cache.contains("a") &&
                   cache.contains("c"));
    }

    // 3. Re-inserting the same key replaces its bytes instead of double counting.
    {
        BookImageCache cache(100);
        cache.insert("a", 60);
        cache.insert("a", 30);
        record("re-insert replaces the byte count", cache.bytes() == 30 && cache.size() == 1);
    }

    // 4. A single entry larger than the budget is kept (never an empty cache).
    {
        BookImageCache cache(100);
        const auto evicted = cache.insert("big", 4096);
        record("oversized single entry is kept",
               evicted.empty() && cache.contains("big") && cache.bytes() == 4096);
    }

    // 5. erase and clear are exact.
    {
        BookImageCache cache(100);
        cache.insert("a", 40);
        cache.insert("b", 40);
        record("erase drops the bytes", cache.erase("a") && cache.bytes() == 40 &&
                                           cache.erase("a") == false);
        cache.clear();
        record("clear empties the cache", cache.size() == 0 && cache.bytes() == 0);
    }

    // 6. Several evictions in one insert (one big entry after many small ones).
    {
        BookImageCache cache(100);
        cache.insert("a", 30);
        cache.insert("b", 30);
        cache.insert("c", 30);
        // 30 + 30 + 30 + 60 = 150: drop a (120), drop b (90), stop.
        const auto evicted = cache.insert("d", 60);
        record("one insert can evict several oldest-first",
               evicted.size() == 2 && evicted[0] == "a" && evicted[1] == "b" &&
                   cache.contains("c") && cache.contains("d") && cache.bytes() == 90);
    }

    // 7. The default budget is 64 MB (27 x 8 MB does not fit uncapped).
    {
        BookImageCache cache;
        const std::size_t all27 = 27u * 2048u * 1024u * 4u;  // 216 MB decoded
        record("default budget is 64 MB",
               cache.budget() == 64u * 1024u * 1024u && all27 > cache.budget());
    }

    record("suite completed", true);
    return getFailCount() == 0;
}

void BookImageCacheTests::record(const std::string& name, bool passed,
                                 const std::string& msg, float ms) {
    results.push_back({name, passed, msg, ms});
}

int BookImageCacheTests::getPassCount() const {
    int n = 0;
    for (const auto& r : results) {
        if (r.passed) ++n;
    }
    return n;
}

int BookImageCacheTests::getFailCount() const {
    int n = 0;
    for (const auto& r : results) {
        if (!r.passed) ++n;
    }
    return n;
}

std::string BookImageCacheTests::getSummary() const {
    return "BookImageCacheTests: Total: " + std::to_string(results.size()) +
           " | Pass: " + std::to_string(getPassCount()) +
           " | Fail: " + std::to_string(getFailCount());
}

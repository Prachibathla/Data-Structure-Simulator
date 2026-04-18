#include "LRUCache.hpp"

LRUCache::LRUCache(int capacity) : capacity(capacity), hits(0), misses(0) {}

void LRUCache::put(const std::string& key, const std::string& value) {
    if (capacity <= 0) return;

    auto it = cacheMap.find(key);
    if (it != cacheMap.end()) {
        // Key exists, update value and move to front
        cacheList.erase(it->second);
    } else {
        // Key doesn't exist
        if (cacheList.size() >= capacity) {
            // Evict least recently used
            auto last = cacheList.back();
            cacheMap.erase(last.key);
            cacheList.pop_back();
        }
    }
    
    cacheList.push_front({key, value});
    cacheMap[key] = cacheList.begin();
}

std::string LRUCache::get(const std::string& key) {
    auto it = cacheMap.find(key);
    if (it != cacheMap.end()) {
        hits++;
        // Move to front
        auto node = *(it->second);
        cacheList.erase(it->second);
        cacheList.push_front(node);
        cacheMap[key] = cacheList.begin();
        return node.value;
    }
    misses++;
    return ""; // Empty string for not found
}

int LRUCache::getCapacity() const { return capacity; }
int LRUCache::getHits() const { return hits; }
int LRUCache::getMisses() const { return misses; }

std::vector<CacheNode> LRUCache::getCacheState() const {
    std::vector<CacheNode> state;
    for (const auto& node : cacheList) {
        state.push_back(node);
    }
    return state;
}

void LRUCache::reset(int newCapacity) {
    capacity = newCapacity;
    cacheList.clear();
    cacheMap.clear();
    hits = 0;
    misses = 0;
}

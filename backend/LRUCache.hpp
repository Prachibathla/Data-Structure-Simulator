#pragma once
#include <unordered_map>
#include <list>
#include <string>
#include <vector>

struct CacheNode {
    std::string key;
    std::string value;
};

class LRUCache {
private:
    int capacity;
    std::list<CacheNode> cacheList;
    std::unordered_map<std::string, std::list<CacheNode>::iterator> cacheMap;
    
    // Stats
    int hits;
    int misses;

public:
    LRUCache(int capacity = 5);
    
    void put(const std::string& key, const std::string& value);
    std::string get(const std::string& key);
    
    int getCapacity() const;
    int getHits() const;
    int getMisses() const;
    
    std::vector<CacheNode> getCacheState() const;
    
    void reset(int newCapacity);
};

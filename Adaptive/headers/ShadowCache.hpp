#ifndef SHADOW_CACHE_HPP
#define SHADOW_CACHE_HPP

#include "Cache.hpp"
#include <string>

class ShadowCache {
private:
    Cache fifoCache;
    Cache lruCache;

public:
    // Creates two independent shadow caches with the given capacity:
    // one using FIFO and the other using LRU.
    ShadowCache(int capacity);

    // Clears both shadow caches before a new evaluation.
    void Clear();

    // Replays the same sequence of GET requests on both shadow caches.
    void Evaluate(const std::string requests[], int count);

    // Returns the statistics of the FIFO shadow cache.
    CacheStats& GetFIFOStats();

    // Returns the statistics of the LRU shadow cache.
    CacheStats& GetLRUStats();

    double GetFIFOHitRate();
    double GetLRUHitRate();
};
#endif
#ifndef SHADOW_CACHE_HPP
#define SHADOW_CACHE_HPP

#include "Cache.hpp"
#include "../../Common/Request.hpp"

class ShadowCache {
    private:
        Cache fifoCache;
        Cache lruCache;

    public:
        explicit ShadowCache(int capacity);
        void Clear();
        void Evaluate(const Request requests[], int count);
        CacheStats& GetFIFOStats();
        CacheStats& GetLRUStats();
        double GetFIFOHitRate();
        double GetLRUHitRate();
};
#endif
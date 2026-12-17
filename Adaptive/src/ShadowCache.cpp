#include "ShadowCache.hpp"
#include "FIFO.hpp"
#include "LRU.hpp"
#include <memory>

ShadowCache::ShadowCache(int capacity): fifoCache(capacity, std::make_unique<FIFO>()), lruCache(capacity, std::make_unique<LRU>()) {}

void ShadowCache::Clear()
{
    fifoCache.Clear();
    lruCache.Clear();
    fifoCache.GetStats().Reset();
    lruCache.GetStats().Reset();
}

void ShadowCache::Evaluate(const Request requests[], int count)
{
    Clear();
    for (int i = 0; i < count; ++i) {
        switch (requests[i].operation) {
            case Operation::PUT:
                fifoCache.Put(requests[i].key, requests[i].value);
                lruCache.Put(requests[i].key, requests[i].value);
                break;
            case Operation::GET:
                fifoCache.Get(requests[i].key);
                lruCache.Get(requests[i].key);
                break;
            case Operation::REMOVE:
                fifoCache.Remove(requests[i].key);
                lruCache.Remove(requests[i].key);
                break;
        }
    }
}

CacheStats& ShadowCache::GetFIFOStats() 
{ 
    return fifoCache.GetStats(); 
}

CacheStats& ShadowCache::GetLRUStats() 
{ 
    return lruCache.GetStats(); 
}

double ShadowCache::GetFIFOHitRate() 
{ 
    return fifoCache.GetStats().GetHitRate(); 
}

double ShadowCache::GetLRUHitRate() 
{ 
    return lruCache.GetStats().GetHitRate(); 
}
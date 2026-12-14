#include "ShadowCache.hpp"
#include "FIFO.hpp"
#include "LRU.hpp"
#include <memory>

ShadowCache::ShadowCache(int capacity): fifoCache(capacity, std::make_unique<FIFO>()),lruCache(capacity, std::make_unique<LRU>())
{}

void ShadowCache::Clear()
{
    fifoCache.Clear();
    lruCache.Clear();
    fifoCache.GetStats().Reset();
    lruCache.GetStats().Reset();
}

void ShadowCache::Evaluate(const std::string requests[], int count)
{
    Clear();
    for (int i = 0; i < count; i++)
    {
        fifoCache.Get(requests[i]);
        lruCache.Get(requests[i]);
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
#include "CacheStats.hpp"

int CacheStats::GetHits() const {
    return hits;
}

int CacheStats::GetMisses() const {
    return misses;
}

int CacheStats::GetEvictions() const {
    return evictions;
}
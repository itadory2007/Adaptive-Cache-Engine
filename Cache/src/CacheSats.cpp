#include "CacheStats.hpp"

void CacheStats::RecordHit()
{
    hits++;
}

void CacheStats::RecordMiss()
{
    misses++;
}

void CacheStats::RecordEviction()
{
    evictions++;
}

int CacheStats::GetHits() const
{
    return hits;
}

int CacheStats::GetMisses() const
{
    return misses;
}

int CacheStats::GetEvictions() const
{
    return evictions;
}

double CacheStats::GetHitRate() const
{
    int total = hits + misses;
    if (total == 0)
    {
        return 0.0;
    }

    return (static_cast<double>(hits) / total) * 100.0;
}

void CacheStats::Reset()
{
    hits = 0;
    misses = 0;
    evictions = 0;
}
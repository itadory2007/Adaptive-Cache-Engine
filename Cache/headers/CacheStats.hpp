#pragma once


class CacheStats {
private:
    int hits = 0;       // GET found the key
    int misses = 0;     // GET did not find the key
    int evictions = 0;  // keys removed automatically because the cache was full

public:
  void RecordEviction();
  int GetHits() const;
  int GetMisses() const;
  int GetEvictions() const;
};
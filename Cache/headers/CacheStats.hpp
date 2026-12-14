#pragma once

class CacheStats {
  private:
      int hits = 0;
      int misses = 0;
      int evictions = 0;

  public:
      void RecordHit();
      void RecordMiss();
      void RecordEviction();

      int GetHits() const;
      int GetMisses() const;
      int GetEvictions() const;

      double GetHitRate() const;

      void Reset();
};
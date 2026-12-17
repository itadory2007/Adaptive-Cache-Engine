#ifndef WORKLOADSESSION_H
#define WORKLOADSESSION_H



#include <string>
#include <vector>
#include "../../Common/Request.hpp"
#include "../../Cache/headers/Cache.hpp"
#include "RequestGenerator.hpp"
#include "WorkloadRunner.hpp"


// Stat collected from running a replay on the cache
struct ReplayStats{
    int total = 0;
    int hits = 0;
    int misses = 0;
    int evictions = 0;
    double hitRate = 0.0;

};

// Holds current seed and requests for seed and replay

class WorkloadSession{
public:
    explicit WorkloadSession(unsigned int initialSeed = 1);


    void seed(unsigned int newSeed, int requestCount, int keyCount);
    bool seedToFile(unsigned int newSeed, int requestCount, int keyCount, const std::string& filename);


    ReplayStats replayCurrent(Cache& cache);

    ReplayStats replayFile(Cache& cache, const std::string& filename);


    unsigned int getCurrentSeed() const;

    const std::vector<Request>& getCurrentRequests() const;

    void setCurrentRequests(const std::vector<Request>& reqs);


private:

    RequestGenerator generator_;

    WorkloadRunner runner_;
    std::vector<Request> currentRequests_;

    
    ReplayStats executeOnCache(Cache& cache, const std::vector<Request>& reqs);
};

#endif
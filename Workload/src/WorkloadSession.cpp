#include "../headers/WorkloadSession.hpp"
#include "../headers/WorkloadFile.hpp"


WorkloadSession::WorkloadSession(unsigned int initialSeed)
    : generator_(initialSeed){}


void WorkloadSession::seed(unsigned int newSeed, int requestCount, int keyCount){

    generator_.setSeed(newSeed);

    currentRequests_ = generator_.generateRandom(requestCount, keyCount);
}



bool WorkloadSession::seedToFile(unsigned int newSeed, int requestCount, int keyCount,
     const std::string& filename){
    seed(newSeed, requestCount, keyCount);
    return WorkloadFile::save(filename, currentRequests_);
}



ReplayStats WorkloadSession::executeOnCache(Cache& cache, const std::vector<Request>& reqs){
   
    cache.GetStats().Reset();

    runner_.run(reqs, [&cache](const Request& req){
        if (req.operation == Operation::GET){
            cache.Get(req.key);

        }else if (req.operation == Operation::PUT){
            cache.Put(req.key, req.value);
        }else if (req.operation == Operation::REMOVE){
            cache.Remove(req.key);

        }
    });


    ReplayStats stats;
    stats.total = static_cast<int>(reqs.size());


    stats.hits = cache.GetStats().GetHits();

    stats.misses = cache.GetStats().GetMisses();

    stats.evictions = cache.GetStats().GetEvictions();
    stats.hitRate = cache.GetStats().GetHitRate();
    return stats;

}


ReplayStats WorkloadSession::replayCurrent(Cache& cache){
    return executeOnCache(cache, currentRequests_);
}


ReplayStats WorkloadSession::replayFile(Cache& cache, const std::string& filename){
    std::vector<Request> fileRequests;
    ReplayStats emptyStats;


    if (!WorkloadFile::load(filename, fileRequests)){
        return emptyStats;
    }


    currentRequests_ = fileRequests;
    return executeOnCache(cache, currentRequests_);

}


unsigned int WorkloadSession::getCurrentSeed() const{
    return generator_.getSeed();
}


const std::vector<Request>& WorkloadSession::getCurrentRequests() const{
    return currentRequests_;
}


void WorkloadSession::setCurrentRequests(const std::vector<Request>& reqs) {
    currentRequests_ = reqs;
}
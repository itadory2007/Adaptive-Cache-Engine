#include "AdaptivePolicy.hpp"
#include "FIFO.hpp"
#include "LRU.hpp"
#include <memory>
#include <stdexcept>

AdaptivePolicy::AdaptivePolicy(Cache* cache, int windowSize, int evaluationInterval): 
mainCache(cache),
rollingWindow(windowSize),
shadowCache(cache->GetCapacity()),
windowSize(windowSize),
evaluationInterval(evaluationInterval),
requestsSinceEvaluation(0)
{
    if (cache == nullptr)
        throw std::invalid_argument("Cache cannot be null");

    if (windowSize <= 0 || evaluationInterval <= 0)
        throw std::invalid_argument("Invalid evaluation settings");

    activePolicy = mainCache->GetPolicy().GetName();
}

void AdaptivePolicy::Evaluate()
{
    std::string* requests = new std::string[windowSize];
    rollingWindow.GetRequests(requests);
    shadowCache.Evaluate(requests, windowSize);
    double fifoRate = shadowCache.GetFIFOStats().GetHits();
    double lruRate = shadowCache.GetLRUStats().GetHits();

    if (fifoRate > lruRate)
    {
        if (activePolicy != "FIFO")
        {
            mainCache->SetPolicy(std::make_unique<FIFO>());
            activePolicy = "FIFO";
        }
    }
    else if (lruRate > fifoRate)
    {
        if (activePolicy != "LRU")
        {
            mainCache->SetPolicy(std::make_unique<LRU>());
            activePolicy = "LRU";
        }
    }

    delete[] requests;
}

void AdaptivePolicy::OnGet(const std::string& key)
{
    rollingWindow.Add(key);
    if (rollingWindow.Size() < windowSize)
    {
        return;
    }
    requestsSinceEvaluation++;
    if (requestsSinceEvaluation >= evaluationInterval)
    {
        Evaluate();
        requestsSinceEvaluation = 0;
    }
}

std::string AdaptivePolicy::GetActivePolicy() const
{
    return activePolicy;
}

void AdaptivePolicy::Reset()
{
    rollingWindow.Clear();
    shadowCache = ShadowCache(mainCache->GetCapacity());
    requestsSinceEvaluation = 0;
}
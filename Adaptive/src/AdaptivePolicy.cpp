#include "AdaptivePolicy.hpp"
#include "FIFO.hpp"
#include "LRU.hpp"
#include <memory>
#include <stdexcept>
#include <vector>

namespace
{
    int GetCapacity(Cache* cache)
    {
        if (cache == nullptr)
        {
            throw std::invalid_argument("Cache cannot be null");
        }
        return cache->GetCapacity();
    }
}

AdaptivePolicy::AdaptivePolicy(Cache* cache, int windowSize, int evaluationInterval): 
mainCache(cache),
rollingWindow(windowSize),
shadowCache(GetCapacity(cache)),
windowSize(windowSize),
evaluationInterval(evaluationInterval),
requestsSinceEvaluation(0),
policyChangeCount(0),
hasEvaluated(false)
{
    if (evaluationInterval <= 0)
    {
        throw std::invalid_argument("Evaluation interval must be positive");
    }
    activePolicy = mainCache->GetPolicy().GetName();
}

void AdaptivePolicy::OnGet(const std::string& key)
{
    rollingWindow.Add(key);
    // Wait until the first W GET requests arrive.
    if (!hasEvaluated)
    {
        if (rollingWindow.Size() == windowSize)
        {
            Evaluate();
            hasEvaluated = true;
            requestsSinceEvaluation = 0;
        }
        return;
    }

    // Evaluate after every E new GET requests.
    requestsSinceEvaluation++;
    if (requestsSinceEvaluation >= evaluationInterval)
    {
        Evaluate();
        requestsSinceEvaluation = 0;
    }
}

void AdaptivePolicy::Evaluate()
{
    std::vector<std::string> requests(windowSize);
    rollingWindow.GetRequests(requests.data());
    shadowCache.Evaluate(requests.data(), windowSize);
    double fifoRate = shadowCache.GetFIFOHitRate();
    double lruRate = shadowCache.GetLRUHitRate();
    std::string selectedPolicy = activePolicy;
    if (fifoRate > lruRate)
    {
        selectedPolicy = "FIFO";
    }
    else if (lruRate > fifoRate)
    {
        selectedPolicy = "LRU";
    }
    // Preserve the current policy when the rates are equal.
    if (selectedPolicy == activePolicy)
    {
        return;
    }
    if (selectedPolicy == "FIFO")
    {
        mainCache->SetPolicy(std::make_unique<FIFO>());
    }
    else if (selectedPolicy == "LRU")
    {
        mainCache->SetPolicy(std::make_unique<LRU>());
    }
    else
    {
        return;
    }
    activePolicy = selectedPolicy;
    policyChangeCount++;
}

std::string AdaptivePolicy::GetActivePolicy() const
{
    return activePolicy;
}

int AdaptivePolicy::GetPolicyChangeCount() const
{
    return policyChangeCount;
}

void AdaptivePolicy::Reset()
{
    rollingWindow.Clear();
    shadowCache.Clear();
    requestsSinceEvaluation = 0;
    hasEvaluated = false;
    activePolicy = mainCache->GetPolicy().GetName();
}
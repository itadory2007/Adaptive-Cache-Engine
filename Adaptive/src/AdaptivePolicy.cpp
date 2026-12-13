#include "AdaptivePolicy.hpp"

#include "FIFO.hpp"
#include "LRU.hpp"

#include <memory>
#include <stdexcept>

AdaptivePolicy::AdaptivePolicy(Cache* mainCache, int windowSize, int evaluationInterval)
    : mainCache(mainCache),
      rollingWindow(windowSize),
      shadowCache(mainCache ? mainCache->GetCapacity() : 1),
      activePolicy("FIFO"),
      evaluationInterval(evaluationInterval),
      windowSize(windowSize),
      requestsSinceEvaluation(0)
{
    if (mainCache == nullptr)
    {
        throw std::invalid_argument("Main cache cannot be null");
    }
    if (windowSize <= 0 || evaluationInterval <= 0)
    {
        throw std::invalid_argument("Window size and evaluation interval must be positive");
    }
    if (dynamic_cast<FIFO*>(&mainCache->GetPolicy()) != nullptr)
    {
        activePolicy = "FIFO";
    }
    else if (dynamic_cast<LRU*>(&mainCache->GetPolicy()) != nullptr)
    {
        activePolicy = "LRU";
    }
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
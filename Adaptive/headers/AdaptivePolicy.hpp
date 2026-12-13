#ifndef ADAPTIVE_POLICY_HPP
#define ADAPTIVE_POLICY_HPP

#include "Cache.hpp"
#include "RollingWindow.hpp"
#include "ShadowCache.hpp"
#include <string>

class AdaptivePolicy {
    private:
    Cache* mainCache;
    RollingWindow rollingWindow;
    ShadowCache shadowCache;
    std::string activePolicy;
    int evaluationInterval;
    int windowSize;
    int requestsSinceEvaluation;

    public:
    AdaptivePolicy(Cache* mainCache, int windowSize, int evaluationInterval);
    void OnGet(const std::string& key);
    void Evaluate();
    std::string GetActivePolicy() const;
    void Reset();
};

#endif
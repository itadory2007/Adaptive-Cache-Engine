#ifndef ADAPTIVE_POLICY_HPP
#define ADAPTIVE_POLICY_HPP

#include "RollingWindow.hpp"
#include "ShadowCache.hpp"
#include <string>

class AdaptivePolicy {
private:
    RollingWindow rollingWindow;
    ShadowCache shadowCache;

    std::string activePolicy;

    int evaluationInterval;
    int windowSize;
    int requestsSinceEvaluation;

public:
    AdaptivePolicy(int capacity, int windowSize, int evaluationInterval);

    void OnGet(const std::string& key);

    void Evaluate();

    std::string GetActivePolicy() const;

    void Reset();
};
#endif
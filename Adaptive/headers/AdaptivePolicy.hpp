#ifndef ADAPTIVE_POLICY_HPP
#define ADAPTIVE_POLICY_HPP

#include "Cache.hpp"
#include "RollingWindow.hpp"
#include "ShadowCache.hpp"
#include "../../Common/Request.hpp"
#include <string>

class AdaptivePolicy {
    private:
        Cache* mainCache;
        RollingWindow rollingWindow;
        ShadowCache shadowCache;
        std::string activePolicy;
        int windowSize;
        int evaluationInterval;
        int requestsSinceEvaluation;
        int policyChangeCount;
        bool hasEvaluated;

    public:
        AdaptivePolicy(Cache* cache, int windowSize, int evaluationInterval);
        void OnRequest(const Request& request);
        void Evaluate();
        std::string GetActivePolicy() const;
        int GetPolicyChangeCount() const;
        void Reset();
};
#endif
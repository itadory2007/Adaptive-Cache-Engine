#ifndef COMMAND_HANDLER_HPP
#define COMMAND_HANDLER_HPP

#include <string>
#include <vector>
#include "../../Common/Request.hpp"
#include "../../Workload/headers/RequestGenerator.hpp"

class Cache;
class AdaptivePolicy;

class CommandHandler {
    private:
        Cache* cache;
        AdaptivePolicy* adaptivePolicy;
        RequestGenerator requestGenerator;
        bool adaptiveMode;
        bool exitRequested;
        std::vector<Request> lastWorkload;

        std::vector<std::string> Tokenize(const std::string& input) const;
        bool LoadWorkloadFromFile(const std::string& fileName, std::vector<Request>& requests) const;
        void ExecuteRequest(Cache& targetCache, const Request& request, bool updateAdaptive);
        void ExecuteWorkload(const std::vector<Request>& requests);
        void CompareWorkload();
        void PrintStats() const;
        static std::string ToUpper(std::string text);

    public:
        explicit CommandHandler(Cache* cache, AdaptivePolicy* adaptivePolicy = nullptr, unsigned int seed = 1);
        void ProcessCommand(const std::string& input);
        bool ShouldExit() const;
};
#endif


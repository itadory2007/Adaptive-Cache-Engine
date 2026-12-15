#include "../headers/CommandHandler.hpp"
#include "../../Cache/headers/Cache.hpp"
#include "../../Cache/headers/FIFO.hpp"
#include "../../Cache/headers/LRU.hpp"
#include "../../Adaptive/headers/AdaptivePolicy.hpp"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <memory>
#include <sstream>
#include <stdexcept>

using namespace std;

CommandHandler::CommandHandler(Cache* cache, AdaptivePolicy* adaptivePolicy, unsigned int seed): cache(cache), adaptivePolicy(adaptivePolicy), requestGenerator(seed), adaptiveMode(false), exitRequested(false)
{
    if (this->cache == nullptr)
    {
        throw invalid_argument("CommandHandler requires a valid Cache pointer");
    }
}

string CommandHandler::ToUpper(string text)
{
    transform(text.begin(), text.end(), text.begin(), [](unsigned char ch) { return static_cast<char>(toupper(ch)); });
    return text;
}

vector<string> CommandHandler::Tokenize(const string& input) const
{
    vector<string> tokens;
    string token;
    stringstream stream(input);
    while (stream >> token)
    {
        tokens.push_back(token);
    }
    return tokens;
}

bool CommandHandler::LoadWorkloadFromFile(const string& fileName, vector<Request>& requests) const
{
    ifstream inputFile(fileName);
    if (!inputFile.is_open())
        return false;

    vector<Request> loaded;
    string line;
    int lineNumber = 0;
    while (getline(inputFile, line))
    {
        ++lineNumber;
        vector<string> parts = Tokenize(line);
        if (parts.empty())
            continue;

        string op = ToUpper(parts[0]);
        Request request{};
        if (op == "GET" && parts.size() == 2)
        {
            request.operation = Operation::GET;
            request.key = parts[1];
        }
        else if (op == "REMOVE" && parts.size() == 2)
        {
            request.operation = Operation::REMOVE;
            request.key = parts[1];
        }
        else if (op == "PUT" && parts.size() == 3)
        {
            try
            {
                size_t used = 0;
                request.value = stoi(parts[2], &used);
                if (used != parts[2].size())
                    return false;
                request.operation = Operation::PUT;
                request.key = parts[1];
            }
            catch (...)
            {
                cerr << "Invalid PUT value at workload line " << lineNumber << ".\n";
                return false;
            }
        }
        else
        {
            cerr << "Invalid workload command at line " << lineNumber << ".\n";
            return false;
        }
        loaded.push_back(request);
    }
    requests = loaded;
    return true;
}

void CommandHandler::ExecuteRequest(Cache& targetCache, const Request& request, bool updateAdaptive)
{
    switch (request.operation)
    {
        case Operation::PUT:
            targetCache.Put(request.key, request.value);
            break;
        case Operation::GET:
            targetCache.Get(request.key);
            if (updateAdaptive && adaptiveMode && adaptivePolicy != nullptr)
                adaptivePolicy->OnGet(request.key);
            break;
        case Operation::REMOVE:
            targetCache.Remove(request.key);
            break;
    }
}

void CommandHandler::ExecuteWorkload(const vector<Request>& requests)
{
    for (const Request& request : requests)
        ExecuteRequest(*cache, request, true);
}

void CommandHandler::PrintStats() const
{
    const CacheStats& stats = cache->GetStats();
    const int getCount = stats.GetHits() + stats.GetMisses();
    cout << "\n----- Cache Statistics -----\n" << "Policy: " << cache->GetPolicy().GetName() << '\n' 
    << "Hits: " << stats.GetHits() << '\n' << "Misses: " << stats.GetMisses() << '\n' << "Evictions: " << stats.GetEvictions() << '\n';
    if (getCount == 0)
        cout << "Hit Rate: N/A\n";
    else
        cout << fixed << setprecision(2) << "Hit Rate: " << stats.GetHitRate() << "%\n";
    cout << "Total GET requests: " << getCount << '\n';
    if (adaptiveMode && adaptivePolicy != nullptr)
        cout << "Policy changes: " << adaptivePolicy->GetPolicyChangeCount() << '\n';
    cout << "----------------------------\n";
}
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
            break;
        case Operation::REMOVE:
            targetCache.Remove(request.key);
            break;
    }

    // Adaptive evaluation must observe the complete request stream, not GETs alone.
    if (updateAdaptive && adaptiveMode && adaptivePolicy != nullptr)
        adaptivePolicy->OnRequest(request);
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

void CommandHandler::CompareWorkload()
{
    if (lastWorkload.empty())
    {
        cout << "No workload is available. Run REPLAY first.\n";
        return;
    }

    Cache fifoCache(cache->GetCapacity(), make_unique<FIFO>());
    Cache lruCache(cache->GetCapacity(), make_unique<LRU>());
    for (const Request& request : lastWorkload)
    {
        ExecuteRequest(fifoCache, request, false);
        ExecuteRequest(lruCache, request, false);
    }

    const CacheStats& fifoStats = fifoCache.GetStats();
    const CacheStats& lruStats = lruCache.GetStats();
    ofstream report("comparison_report.txt");
    if (!report)
    {
        cout << "Could not create comparison_report.txt\n";
        return;
    }

    auto writeStats = [](ostream& out, const string& name, const CacheStats& stats)
    {
        int total = stats.GetHits() + stats.GetMisses();
        out << name << '\n' << "Hits: " << stats.GetHits() << '\n' << "Misses: " << stats.GetMisses() << '\n';
        if (total == 0)
            out << "Hit Rate: N/A\n";
        else
            out << fixed << setprecision(2) << "Hit Rate: " << stats.GetHitRate() << "%\n";
        out << "Evictions: " << stats.GetEvictions() << "\n\n";
    };

    report << "Adaptive Cache Engine - Workload Comparison\n" << "Workload requests: " << lastWorkload.size() << '\n' << "Cache capacity: " << cache->GetCapacity() << "\n\n";
    writeStats(report, "FIFO", fifoStats);
    writeStats(report, "LRU", lruStats);
    report.close();

    cout << "\n----- Workload Comparison -----\n";
    writeStats(cout, "FIFO", fifoStats);
    writeStats(cout, "LRU", lruStats);
    cout << "Report saved to comparison_report.txt\n";
}

void CommandHandler::ProcessCommand(const string& input)
{
    vector<string> tokens = Tokenize(input);
    if (tokens.empty())
        return;
    const string command = ToUpper(tokens[0]);

    if (command == "PUT")
    {
        if (tokens.size() != 3)
        {
            cout << "Usage: PUT <key> <value>\n";
            return;
        }
        try
        {
            size_t used = 0;
            int value = stoi(tokens[2], &used);
            if (used != tokens[2].size())
            {
                throw invalid_argument("value");
            }
            PutResult result = cache->Put(tokens[1], value);
            if (adaptiveMode && adaptivePolicy != nullptr)
                adaptivePolicy->OnRequest(Request{Operation::PUT, tokens[1], value});
            cout << (result.Update ? "Key updated.\n" : "Key inserted.\n");
            if (result.Evicted)
            {
                cout << "Evicted key: " << result.EvictedKey << '\n';
            }
        }
        catch (...)
        {
            cout << "Invalid value. PUT value must be an integer.\n";
        }
    }
    else if (command == "GET")
    {
        if (tokens.size() != 2)
        {
            cout << "Usage: GET <key>\n";
            return;
        }
        int missesBefore = cache->GetStats().GetMisses();
        int value = cache->Get(tokens[1]);
        if (adaptiveMode && adaptivePolicy != nullptr)
            adaptivePolicy->OnRequest(Request{Operation::GET, tokens[1], 0});
        if (cache->GetStats().GetMisses() > missesBefore)
            cout << "MISS: key not found.\n";
        else
            cout << "HIT: " << value << '\n';
    }
    else if (command == "REMOVE")
    {
        if (tokens.size() != 2)
        {
            cout << "Usage: REMOVE <key>\n";
            return;
        }
        bool removed = cache->Remove(tokens[1]);
        if (adaptiveMode && adaptivePolicy != nullptr)
            adaptivePolicy->OnRequest(Request{Operation::REMOVE, tokens[1], 0});
        cout << (removed ? "Key removed.\n" : "Key not found.\n");
    }
    else if (command == "DISPLAY")
    {
        if (tokens.size() != 1)
            cout << "Usage: DISPLAY\n";
        else
            cache->Display();
    }
    else if (command == "STATS")
    {
        if (tokens.size() != 1)
            cout << "Usage: STATS\n";
        else
            PrintStats();
    }
    else if (command == "MODE")
    {
        if (tokens.size() != 2)
        {
            cout << "Usage: MODE FIFO | MODE LRU | MODE ADAPTIVE\n";
            return;
        }
        string mode = ToUpper(tokens[1]);
        if (mode == "FIFO")
        {
            cache->SetPolicy(make_unique<FIFO>());
            adaptiveMode = false;
            if (adaptivePolicy != nullptr) adaptivePolicy->Reset();
            cout << "Mode changed to FIFO.\n";
        }
        else if (mode == "LRU")
        {
            cache->SetPolicy(make_unique<LRU>());
            adaptiveMode = false;
            if (adaptivePolicy != nullptr) adaptivePolicy->Reset();
            cout << "Mode changed to LRU.\n";
        }
        else if (mode == "ADAPTIVE")
        {
            if (adaptivePolicy == nullptr)
            {
                cout << "Adaptive mode is unavailable.\n";
                return;
            }
            adaptivePolicy->Reset();
            adaptiveMode = true;
            cout << "Mode changed to ADAPTIVE. Current policy: " << adaptivePolicy->GetActivePolicy() << '\n';
        }
        else
            cout << "Unknown mode. Use FIFO, LRU or ADAPTIVE.\n";
    }
    else if (command == "SEED")
    {
        if (tokens.size() != 2)
        {
            cout << "Usage: SEED <unsigned_integer>\n";
            return;
        }
        try
        {
            if (!tokens[1].empty() && tokens[1][0] == '-')
                throw invalid_argument("negative seed");
            size_t used = 0;
            unsigned long value = stoul(tokens[1], &used);
            if (used != tokens[1].size() || value > numeric_limits<unsigned int>::max())
                throw out_of_range("seed");
            requestGenerator.setSeed(static_cast<unsigned int>(value));
            cout << "Seed set to " << requestGenerator.getSeed() << ".\n";
        }
        catch (...)
        {
            cout << "Invalid seed. Please enter a non-negative integer.\n";
        }
    }
    else if (command == "REPLAY")
    {
        vector<Request> workload;
        if (tokens.size() == 3 && ToUpper(tokens[1]) == "FILE")
        {
            if (!LoadWorkloadFromFile(tokens[2], workload))
            {
                cout << "Could not load workload file or invalid file format.\n";
                return;
            }
        }
        else if (tokens.size() == 3)
        {
            try
            {
                size_t usedCount = 0, usedKeys = 0;
                int count = stoi(tokens[1], &usedCount);
                int keyCount = stoi(tokens[2], &usedKeys);
                if (usedCount != tokens[1].size() || usedKeys != tokens[2].size() || count < 0 || keyCount <= 0)
                    throw invalid_argument("arguments");
                workload = requestGenerator.generateRandom(count, keyCount);
            }
            catch (...)
            {
                cout << "Usage: REPLAY <requestCount> <keyCount>\n";
                return;
            }
        }
        else
        {
            cout << "Usage: REPLAY <requestCount> <keyCount>\n" << "   or: REPLAY FILE <fileName>\n";
            return;
        }
        lastWorkload = workload;
        ExecuteWorkload(lastWorkload);
        cout << "Replayed " << lastWorkload.size() << " requests using seed " << requestGenerator.getSeed() << ".\n";
    }
        else if (command == "COMPARE")
    {
        if (tokens.size() != 1)
            cout << "Usage: COMPARE\n";
        else
            CompareWorkload();
    }
    else if (command == "CLEAR")
    {
        if (tokens.size() != 1)
        {
            cout << "Usage: CLEAR\n";
            return;
        }
        cache->Clear();
        cache->GetStats().Reset();
        if (adaptivePolicy != nullptr) adaptivePolicy->Reset();
        lastWorkload.clear();
        adaptiveMode = false;
        cout << "Cache, statistics and saved workload cleared.\n";
    }
    else if (command == "EXIT")
    {
        if (tokens.size() != 1)
            cout << "Usage: EXIT\n";
        else
        {
            exitRequested = true;
            cout << "Exiting...\n";
        }
    }
    else
        cout << "Unknown command.\n";
}

bool CommandHandler::ShouldExit() const
{
    return exitRequested;
}
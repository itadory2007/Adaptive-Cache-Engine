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

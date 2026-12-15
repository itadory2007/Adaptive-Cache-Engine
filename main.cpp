#include <iostream>
#include <memory>
#include <string>
#include "Cache/headers/Cache.hpp"
#include "Cache/headers/FIFO.hpp"
#include "Adaptive/headers/AdaptivePolicy.hpp"
#include "CLI/headers/CommandHandler.hpp"

int main()
{
    const int capacity = 100;
    const int windowSize = 100;
    const int evaluationInterval = 25;
    Cache cache(capacity, std::make_unique<FIFO>());
    AdaptivePolicy adaptivePolicy(&cache, windowSize, evaluationInterval);
    CommandHandler handler(&cache, &adaptivePolicy, 1);
    std::string input;
    std::cout << "===== Adaptive Cache Engine =====\n";
    std::cout << "Type EXIT to quit.\n";
    while (!handler.ShouldExit())
    {
        std::cout << "\n> ";
        if (!std::getline(std::cin, input))
            break;
        handler.ProcessCommand(input);
    }
    return 0;
}
#ifndef REQUESTGENERATOR_H
#define REQUESTGENERATOR_H

#include <vector>
#include "../../Common/Request.hpp"

// Helper class that makes random requests
// The same seed always gives the same requests, so an experiment
// can be repeated exactly (this is used by the SEED command)
class RequestGenerator {
public:
    // seed-> starting number for the random generator
    explicit RequestGenerator(unsigned int seed);

    // Changes the seed and starts the random numbers again from the beginning
    void setSeed(unsigned int seed);

    // Starts the random numbers again from the current seed
    void reset();

    unsigned int getSeed() const;

    // returns a random number from 0 to limit-1
    // if limit is 1 or less-> it returns 0.
    int nextInt(int limit);

    // Creates count random requests that use the keys K1.K<keyCount>
    // About 70% are GET and 20% are PUT and 10% are REMOVE
    // It always starts from the seed so calling it twice gives the same list
    std::vector<Request> generateRandom(int count, int keyCount);

private:
    unsigned int seed_; 
    unsigned int state_;
};

#endif
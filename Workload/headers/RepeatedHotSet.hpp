#ifndef REPEATEDHOTSET_H
#define REPEATEDHOTSET_H

#include <vector>
#include "Workload.hpp"

// Workload that uses only a small group of keys (hot set)and asks for them again and again...

class RepeatedHotSet : public Workload {
public:
    // hotSetSize: how many different keys are in the hot set (keys 1.hotSetSize)
    // seed: starting number for the random generator
    RepeatedHotSet(int hotSetSize, unsigned int seed);

    // Creates "count" GET requests using only the hot keys
    std::vector<Request> generate(int count) override;

private:
    int hotSetSize_;
    unsigned int seed_;    // the seed given by the user (never changes)
    unsigned int state_;   // the current number of the random generator

    // Simple random number generator 
    int nextRandom();
};

#endif
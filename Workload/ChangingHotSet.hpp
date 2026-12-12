#ifndef CHANGINGHOTSET_H
#define CHANGINGHOTSET_H

#include <vector>
#include "Workload.hpp"

// Workload with two hot sets **** The first half of the requests mostly uses the first set
// After that the second set takes its place
class ChangingHotSet : public Workload {
public:
    // hotSetSize-> how many keys are in each hot set
    // secondSetStartKey-> the first key of the second set(it must be different from the keys 1.hotSetSize)
    // seed-> starting number for the random generator
    ChangingHotSet(int hotSetSize, int secondSetStartKey, unsigned int seed);

    // Creates "count" GET requests  The hot set changes in the middle
    std::vector<Request> generate(int count) override;

private:
    int hotSetSize_;
    int secondSetStartKey_;
    unsigned int seed_;    // the seed given by the user (that never changes*)
    unsigned int state_;   // the current number of the random generator...

    // Simple random number generator
    int nextRandom();
};

#endif
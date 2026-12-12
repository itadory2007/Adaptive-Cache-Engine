#include "../headers/ChangingHotSet.hpp"

ChangingHotSet::ChangingHotSet(int hotSetSize, int secondSetStartKey, unsigned int seed) {
    // each hot set needs at least one key
    if (hotSetSize < 1) {
        hotSetSize = 1;
    }
    hotSetSize_ = hotSetSize;
    secondSetStartKey_ = secondSetStartKey;
    seed_ = seed;
    state_ = seed;
}

int ChangingHotSet::nextRandom() {
    // Linear congruential generator-> just a simple way to get random numbers
    state_ = state_ * 1103515245u + 12345u;
    return (state_ / 65536u) % 32768u;
}

std::vector<Request> ChangingHotSet::generate(int count) {
    std::vector<Request> requests;

    state_ = seed_;

    // The hot set changes in the middle of the requests
    int changePoint = count / 2;

    for (int i = 0; i < count; i++) {
        bool inFirstPart = (i < changePoint);

        // About 90% of the requests use the current hot set and about 10% use the other set
        bool useCurrentSet = (nextRandom() % 100) < 90;

        bool useFirstSet;
        if (inFirstPart) {
            useFirstSet = useCurrentSet;
        } else {
            useFirstSet = !useCurrentSet;
        }

        int position = nextRandom() % hotSetSize_;
        int key;
        if (useFirstSet) {
            key = 1 + position;  // keys 1.hotSetSize
        } else {
            key = secondSetStartKey_ + position;   // keys of the second set...
        }

        Request request;
        request.operation = Operation::GET;
        request.key = key;
        request.value = 0;
        requests.push_back(request);
    }

    return requests;
}
#include "../headers/RepeatedHotSet.hpp"

RepeatedHotSet::RepeatedHotSet(int hotSetSize, unsigned int seed) {
    // a hot set needs at least one key
    if (hotSetSize < 1) {
        hotSetSize = 1;
    }
    hotSetSize_ = hotSetSize;
    seed_ = seed;
    state_ = seed;
}

int RepeatedHotSet::nextRandom() {
    // Linear congruential generator-> a very simple way to get random numbers
    state_ = state_ * 1103515245u + 12345u;
    return (state_ / 65536u) % 32768u;
}

std::vector<Request> RepeatedHotSet::generate(int count) {
    std::vector<Request> requests;

    // Start from the seed every time, so the same seed gives the same result everytime
    state_ = seed_;

    for (int i = 0; i < count; i++) {
        int keyNumber;
        int chance = nextRandom() % 100;

        if (chance < 50 && hotSetSize_ >= 2) {
            keyNumber = 1 + nextRandom() % 2;
        } else {
            keyNumber = 1 + nextRandom() % hotSetSize_;
        }

        Request request;
        request.operation = Operation::GET;
        request.key = makeKey(keyNumber);
        request.value = 0;
        requests.push_back(request);
    }

    return requests;
}
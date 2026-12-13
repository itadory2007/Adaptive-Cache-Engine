#include "../headers/ChangingHotSet.hpp"

ChangingHotSet::ChangingHotSet(int hotSetSize, int secondSetStartKey, unsigned int seed) {
    

    if (hotSetSize < 1) {
        hotSetSize = 1;
    }
    hotSetSize_ = hotSetSize;
    secondSetStartKey_ = secondSetStartKey;
    seed_ = seed;
    state_ = seed;
}

int ChangingHotSet::nextRandom() {
   
    state_ = state_ * 1103515245u + 12345u;
    return (state_ / 65536u) % 32768u;
}

std::vector<Request> ChangingHotSet::generate(int count) {
    std::vector<Request> requests;

    // Start from the seed every time, so the same seed gives the same result eveytime...
    state_ = seed_;

    // The hot set changes in the middle of the requests
    int changePoint = count / 2;

    for (int i = 0; i < count; i++) {
       
        bool inFirstPart = (i < changePoint);

        // about 90% of the requests use the current hot set and about 10% use the other set
        bool useCurrentSet = (nextRandom() % 100) < 90;

        bool useFirstSet;
        if (inFirstPart) {
            useFirstSet = useCurrentSet;
        } else {
            useFirstSet = !useCurrentSet;
        }

        int position = nextRandom() % hotSetSize_;
        int keyNumber;
        if (useFirstSet) {
            keyNumber = 1 + position; // keys 1.hotSetSize
        } else {
            keyNumber = secondSetStartKey_ + position;   // keys of the second set
        }

        Request request;
        request.operation = Operation::GET;
        request.key = makeKey(keyNumber);
        request.value = 0;
        requests.push_back(request);
    }

    return requests;
}
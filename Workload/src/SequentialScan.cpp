#include "../headers/SequentialScan.hpp"

SequentialScan::SequentialScan(int startKey) {
    startKey_ = startKey;
}

std::vector<Request> SequentialScan::generate(int count) {
    std::vector<Request> requests;

    for (int i = 0; i < count; i++) {
        Request request;
        request.operation = Operation::GET;
        request.key = makeKey(startKey_ + i);   // a new key every time
        request.value = 0;
        requests.push_back(request);
    }

    return requests;
}
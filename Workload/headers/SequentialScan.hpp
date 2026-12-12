#ifndef SEQUENTIALSCAN_H
#define SEQUENTIALSCAN_H

#include <vector>
#include "Workload.hpp"

// Workload that asks for many different keys, one after another
// every key is requested only once
class SequentialScan : public Workload {
public:
    // startKey: the first key of the scan
    explicit SequentialScan(int startKey);

    // Creates "count" GET requests with different keys
    std::vector<Request> generate(int count) override;

private:
    int startKey_;
};

#endif
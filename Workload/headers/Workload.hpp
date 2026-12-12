#ifndef WORKLOAD_H
#define WORKLOAD_H

#include <vector>
#include "../../Common/Request.hpp"

// Base class for all workloads.
//  workload creates a list of requests for the cache
class Workload {
public:
    // Virtual destructor, needed for base classes.
    virtual ~Workload() {}

    // Creates "count" requests and returns them in a vector.
    
    virtual std::vector<Request> generate(int count) = 0;
};

#endif
#ifndef REQUEST_H
#define REQUEST_H

#include "Operation.hpp"

// One request for the cache.

struct Request {
    Operation operation;  // GET, PUT or REMOVE
    int key;              // the key of the data
    int value = 0;        // only used for PUT, stays 0 for GET and REMOVE
};

#endif
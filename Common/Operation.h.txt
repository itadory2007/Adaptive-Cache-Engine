#ifndef OPERATION_H
#define OPERATION_H

// The type of a request that can be sent to the cache.
enum class Operation {
    GET,
    PUT,
    REMOVE
};

#endif
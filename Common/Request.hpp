#ifndef REQUEST_H
#define REQUEST_H

#include <string>
#include "Operation.hpp"

// One request for the cache
struct Request {
    Operation operation;  // GET or PUT or REMOVE
    std::string key;     
    int value = 0;        // only used for PUT -> stays 0 for GET and REMOVE
};

// Makes a key from a number-> makeKey(5) gives K5
inline std::string makeKey(int number) {
    return "K" + std::to_string(number);
}

#endif
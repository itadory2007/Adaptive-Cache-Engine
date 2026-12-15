#ifndef REPEATEDHOTSET_H
#define REPEATEDHOTSET_H



#include <vector>
#include "Workload.hpp"
#include "RequestGenerator.hpp"


// Workload that uses only a small group of keys (hot set)and asks for them again and again


class RepeatedHotSet : public Workload{
public:

    RepeatedHotSet(int hotSetSize, unsigned int seed);
    std::vector<Request> generate(int count) override;

private:
    int hotSetSize_;
    RequestGenerator generator_; 

    
};

#endif
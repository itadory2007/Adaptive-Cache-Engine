#ifndef CHANGINGHOTSET_H
#define CHANGINGHOTSET_H



#include <vector>
#include "Workload.hpp"
#include "RequestGenerator.hpp"

// Workload with two hot sets the first half of the requests mostly uses the first set 


class ChangingHotSet : public Workload{
public:
  
    ChangingHotSet(int hotSetSize, int secondSetStartKey, unsigned int seed);

    // creates count GET requests The hot set changes in the middle
    std::vector<Request> generate(int count) override;


private:
    int hotSetSize_;
    int secondSetStartKey_;
    RequestGenerator generator_; 
};

#endif
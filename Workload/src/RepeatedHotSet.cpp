#include "../headers/RepeatedHotSet.hpp"

RepeatedHotSet::RepeatedHotSet(int hotSetSize, unsigned int seed) : generator_(seed){
    if (hotSetSize < 1) {
        hotSetSize = 1;
    }
    hotSetSize_ = hotSetSize;
}

std::vector<Request> RepeatedHotSet::generate(int count){
    std::vector<Request> requests;


    generator_.reset();

    for (int i = 0; i < count; i++){
        int keyNumber;
        int chance = generator_.nextInt(100);

        if (chance < 50 && hotSetSize_ >= 2){
            keyNumber = 1 + generator_.nextInt(2);
        } else{
            keyNumber = 1 + generator_.nextInt(hotSetSize_);
        }


        Request request;
        request.operation = Operation::GET;
        request.key = makeKey(keyNumber);
        request.value = 0;
        requests.push_back(request);
    }


    
    return requests;
}
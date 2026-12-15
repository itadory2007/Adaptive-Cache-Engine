#include "../headers/ChangingHotSet.hpp"


ChangingHotSet::ChangingHotSet(int hotSetSize, int secondSetStartKey, unsigned int seed)
    : generator_(seed){
   
    if (hotSetSize < 1){
        hotSetSize = 1;
    }
    hotSetSize_ = hotSetSize;
    secondSetStartKey_ = secondSetStartKey;
}

std::vector<Request> ChangingHotSet::generate(int count){
    std::vector<Request> requests;


    generator_.reset();

    int changePoint = count / 2;

    for (int i = 0; i < count; i++){
       
        bool inFirstPart =(i < changePoint);

        // about 90% of the requests use the current hot set and about 10% use the other set
        bool useCurrentSet = generator_.nextInt(100)< 90;

        bool useFirstSet;
        if (inFirstPart){
            useFirstSet = useCurrentSet;
        } else{
            useFirstSet = !useCurrentSet;
        }

        int position = generator_.nextInt(hotSetSize_);
        int keyNumber;
        if (useFirstSet){
            keyNumber = 1 + position; 
        } else{
            keyNumber = secondSetStartKey_ + position; 
        }


        Request request;
        request.operation = Operation::GET;
        request.key = makeKey(keyNumber);
        request.value = 0;
        requests.push_back(request);
    }

    
    return requests;
}
#include "../headers/RequestGenerator.hpp"

RequestGenerator::RequestGenerator(unsigned int seed){
    seed_ = seed;
    state_ = seed;
}
void RequestGenerator::setSeed(unsigned int seed){
    seed_ = seed;
    reset();
}
void RequestGenerator::reset(){
    state_ = seed_;
}
unsigned int RequestGenerator::getSeed() const{
    return seed_;
}
int RequestGenerator::nextInt(int limit) {
    if (limit <= 1) {
        return 0;
    }
    // Linear congruential generator->simple way to get random numbers
    state_ = state_ * 1103515245u + 12345u;
    int number = (state_ / 65536u) % 32768u;

    return number % limit;
}


std::vector<Request> RequestGenerator::generateRandom(int count, int keyCount){
    std::vector<Request> requests;
    if (keyCount < 1){
        keyCount = 1;
    }

    reset();

    for (int i = 0; i < count; i++){
        Request request;
        request.key = makeKey(1 + nextInt(keyCount));

       
        int chance = nextInt(100);
        if (chance < 70){
            request.operation = Operation::GET;
            request.value = 0;
        } else if(chance < 90) {
            request.operation = Operation::PUT;
            request.value = nextInt(1000);
        } else{
            request.operation = Operation::REMOVE;
            request.value = 0;
        }

        
        requests.push_back(request);
    }

    return requests;
}
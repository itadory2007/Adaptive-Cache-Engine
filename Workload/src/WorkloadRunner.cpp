#include "../headers/WorkloadRunner.hpp"
#include "../headers/WorkloadFile.hpp"



ReplayResult WorkloadRunner::run(const std::vector<Request>& requests, RequestHandler handler){
    ReplayResult result;
    result.totalRequests = static_cast<int>(requests.size());


    for (const Request& req : requests){

        if (req.operation == Operation::GET){

            result.getCount++;

        }else if (req.operation == Operation::PUT){

            result.putCount++;

        }else if (req.operation == Operation::REMOVE){
            result.removeCount++;

        }


        
        if (handler) {
            handler(req);
        }

    }



    result.completed = true;
    return result;

}

ReplayResult WorkloadRunner::runFromFile(const std::string& filename, RequestHandler handler){
    std::vector<Request> loadedRequests;
    ReplayResult result;

    

    if (!WorkloadFile::load(filename, loadedRequests)){
        result.completed = false;
        return result;
    }

    
    return run(loadedRequests, handler);
}
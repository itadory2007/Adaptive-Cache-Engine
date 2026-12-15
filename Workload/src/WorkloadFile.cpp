#include "../headers/WorkloadFile.hpp"


#include <fstream>
#include <sstream>

bool WorkloadFile::save(const std::string& filename, const std::vector<Request>& requests){
    std::ofstream file(filename);
    if (!file.is_open()) {
        return false;

    }



    for (const Request& request : requests){
        if (request.operation == Operation::GET){
            file << "GET " << request.key << "\n";
        } else if (request.operation == Operation::PUT){
            file << "PUT " << request.key << " " << request.value << "\n";
        } else{
            file << "REMOVE " << request.key << "\n";
        }

    }

    return file.good();
}


bool WorkloadFile::load(const std::string& filename, std::vector<Request>& requests){
    std::ifstream file(filename);
    if(!file.is_open()) {
        return false;
    }

    // at first read everything into a temporary list -> this way "requests" stays the same if the file has an error
    std::vector<Request> loaded;
    std::string line;

    while (std::getline(file, line)){
        std::istringstream words(line);

        std::string type;
        if (!(words >> type)) {
            continue;

        }

        Request request;
        if (!(words >> request.key)) {
            return false;

        }

        if (type == "GET"){
            request.operation = Operation::GET;
            request.value = 0;
        }else if (type == "PUT"){
            request.operation = Operation::PUT;
            if(!(words >> request.value)){
                return false; 
            }
        }else if (type == "REMOVE"){
            request.operation = Operation::REMOVE;
            request.value = 0;
        } else{
            return false;
        }

        loaded.push_back(request);
    }

    requests = loaded;
    return true;
}
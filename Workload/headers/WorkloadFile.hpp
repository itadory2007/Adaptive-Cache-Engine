#ifndef WORKLOADFILE_H
#define WORKLOADFILE_H


#include <string>
#include <vector>
#include "../../Common/Request.hpp"

// Saves and loads a list of requests using a text file


class WorkloadFile {
public:
    // saves the requests to the file
    // returns true if it worked and false if there was an error
    static bool save(const std::string& filename, const std::vector<Request>& requests);


    // Loads the requests from the file into "requests"
    // If it returns false, "requests" is not changed
    
    static bool load(const std::string& filename, std::vector<Request>& requests);
};

#endif
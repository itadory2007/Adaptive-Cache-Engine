#ifndef WORKLOADRUNNER_H
#define WORKLOADRUNNER_H


#include <functional>
#include <string>
#include <vector>
#include "../../Common/Request.hpp"


struct ReplayResult{
    int totalRequests = 0;
    int getCount = 0;
    int putCount = 0;
    int removeCount = 0;
    bool completed = false;
};




class WorkloadRunner{
public:
    using RequestHandler = std::function<void(const Request&)>;

    ReplayResult run(const std::vector<Request>& requests, RequestHandler handler= nullptr);
    ReplayResult runFromFile(const std::string& filename, RequestHandler handler= nullptr);
};


#endif
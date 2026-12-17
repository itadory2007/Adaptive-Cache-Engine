#ifndef ROLLING_WINDOW_HPP
#define ROLLING_WINDOW_HPP

#include <vector>
#include "../../Common/Request.hpp"

class RollingWindow {
    private:
        std::vector<Request> requests;
        int capacity;
        int front;
        int currentSize;

    public:
        explicit RollingWindow(int capacity);
        void Add(const Request& request);
        std::vector<Request> GetRequests() const;
        void Clear();
        int Size() const;
        int GetCapacity() const;
};
#endif
#include "RollingWindow.hpp"
#include <stdexcept>

RollingWindow::RollingWindow(int capacity)
    : requests(capacity > 0 ? capacity : 0), capacity(capacity), front(0), currentSize(0)
{
    if (capacity <= 0)
        throw std::invalid_argument("Window capacity must be positive");
}

void RollingWindow::Add(const Request& request)
{
    if (currentSize < capacity) 
    {
        requests[(front + currentSize) % capacity] = request;
        ++currentSize;
    } 
    else 
    {
        requests[front] = request;
        front = (front + 1) % capacity;
    }
}

std::vector<Request> RollingWindow::GetRequests() const
{
    std::vector<Request> result;
    result.reserve(currentSize);
    for (int i = 0; i < currentSize; ++i)
        result.push_back(requests[(front + i) % capacity]);
    return result;
}

void RollingWindow::Clear()
{
    front = 0;
    currentSize = 0;
}

int RollingWindow::Size() const 
{ 
    return currentSize; 
}

int RollingWindow::GetCapacity() const 
{ 
    return capacity; 
}
#include "RollingWindow.hpp"
#include <stdexcept>

RollingWindow::RollingWindow(int capacity): capacity(capacity), currentSize(0), front(0)
{
    if (capacity <= 0) 
    {
        throw std::invalid_argument("Capacity must be positive");
    }
    requests = new std::string[capacity];
}

RollingWindow::~RollingWindow()
{
    delete[] requests;
}

void RollingWindow::Add(const std::string& key)
{
    if (currentSize < capacity) {
        int index = (front + currentSize) % capacity;
        requests[index] = key;
        currentSize++;
    }
    else {
        requests[front] = key;
        front = (front + 1) % capacity;
    }
}

std::string* RollingWindow::GetRequests(std::string output[]) const
{
    for (int i = 0; i < currentSize; i++) {
        int index = (front + i) % capacity;
        output[i] = requests[index];
    }
    return output;
}

void RollingWindow::Clear()
{
    currentSize = 0;
    front = 0;
}

int RollingWindow::Size() const
{
    return currentSize;
}

int RollingWindow::GetCapacity() const
{
    return capacity;
}


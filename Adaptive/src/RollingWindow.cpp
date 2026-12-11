#include "RollingWindow.hpp"
#include <stdexcept>

RollingWindow::RollingWindow(int capacity): capacity(capacity), currentSize(0), front(0)
{
    if (capacity <= 0) 
    {
        throw std::invalid_argument("Capacity must be positive");
    }
    requests = new int[capacity];
}

RollingWindow::~RollingWindow()
{
    delete[] requests;
}

void RollingWindow::add(int key)
{
    if (currentSize < capacity) {
        int index = (front + currentSize) % capacity;
        requests[index] = key;
        currentSize++;
    }
    else 
    {
        requests[front] = key;
        front = (front + 1) % capacity;
    }
}

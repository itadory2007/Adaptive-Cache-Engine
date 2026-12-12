#ifndef ROLLING_WINDOW_HPP
#define ROLLING_WINDOW_HPP

#include<string>

class RollingWindow {
    private:
        std::string* requests; // Dynamic array used to store recent GET request keys.
        int capacity; // Maximum number of requests the window can store.
        int currentSize; // Current number of requests stored in the window.
        int front; // Index of the oldest request in the circular buffer.

    public:
        // Constructor: Initializes the window with the given capacity.
        // Allocates memory for the requests array and initializes its variables.
        RollingWindow(int capacity);

        // Destructor: Releases the dynamically allocated memory.
        ~RollingWindow();

        // Disables copy construction and copy assignment to prevent shallow copying
        // and multiple objects sharing the same dynamically allocated array.
        RollingWindow(const RollingWindow&) = delete;
        RollingWindow& operator=(const RollingWindow&) = delete;

        // Adds a new GET request key to the window.
        // If the window is full, the oldest request is overwritten.
        void Add(const std::string& key);

        // Copies all stored request keys into the output array in chronological order
        // (from the oldest request to the newest request).
        std::string* GetRequests(std::string output[]) const;

        // Removes all logical entries from the window without deallocating its memory.
        void Clear();

        // Returns the current number of requests stored in the window.
        int Size() const;

        // Returns the maximum capacity of the window.
        int GetCapacity() const;
};
#endif
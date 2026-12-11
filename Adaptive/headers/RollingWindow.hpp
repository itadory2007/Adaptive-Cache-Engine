#ifndef ROLLING_WINDOW_H
#define ROLLING_WINDOW_H

class RollingWindow {
    private:
        int* requests;
        int capacity;
        int currentSize;
        int front;

    public:
        RollingWindow(int capacity);
        ~RollingWindow();
        RollingWindow(const RollingWindow&) = delete;
        RollingWindow& operator=(const RollingWindow&) = delete;
        void Add(int key);
        void GetRequests(int output[]) const;
        void Clear();
        int Size() const;
        int GetCapacity() const;
};
#endif
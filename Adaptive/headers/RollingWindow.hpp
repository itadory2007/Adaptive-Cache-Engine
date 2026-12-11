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
        void add(int key);
        void getRequests(int output[]) const;
        void clear();
        int size() const;
        int getCapacity() const;
};
#endif
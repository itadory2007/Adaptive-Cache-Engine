#include <iostream>
#include <string>

//using namespace std;

/*string SelectPolicy(string currentPolicy, double fifoHitRate, double lruHitRate)
{
    if (fifoHitRate > lruHitRate)
        return "FIFO";

    if (lruHitRate > fifoHitRate)
        return "LRU";

    return currentPolicy;
}

int main()
{
    string currentPolicy = "LRU";

    cout << "Test 1: ";
    currentPolicy = SelectPolicy(currentPolicy, 0.8, 0.6);
    cout << currentPolicy << endl;

    cout << "Test 2: ";
    currentPolicy = SelectPolicy(currentPolicy, 0.4, 0.7);
    cout << currentPolicy << endl;

    cout << "Test 3: ";
    currentPolicy = SelectPolicy(currentPolicy, 0.6, 0.6);
    cout << currentPolicy << endl;

    return 0;
}*/
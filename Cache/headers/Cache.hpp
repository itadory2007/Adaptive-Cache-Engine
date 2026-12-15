#pragma once
#include<iostream>
#include<unordered_map>
#include<string>
#include<memory>
#include"CachePolicy.hpp"
#include"CacheStats.hpp"

struct PutResult{
    bool Update{}; // true: means the key was already in the cache and only its value was updated (no new key was added).
    bool Evicted{};// True: means the cache was full, so another key was removed to make space.
    std::string EvictedKey{};// It holds a key that was removed to make space for the opening.
};

class Cache {

    private:
    int capacity;

    std::unordered_map<std::string, int> data;
    std::unique_ptr<CachePolicy> Policy;
    
    CacheStats states;
    

    public:
    
    Cache(int , std::unique_ptr<CachePolicy> );

    PutResult Put(std::string, int);    // Add a new key or update an existing one; evicts a key if the cache is full.
    int Get(std::string);
    bool Remove(std::string);
    void Display();
    void Clear();    // Removes all entries and the policy's order (stats are kept).
    void SetPolicy(std::unique_ptr<CachePolicy> );    // Switches to another policy without losing any data.
    CachePolicy& GetPolicy();   // active policy 
    CacheStats& GetStats();     // hits, misses, evictions
    int GetCapacity();


};
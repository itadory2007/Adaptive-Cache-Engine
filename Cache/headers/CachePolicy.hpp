#pragma once
#include<string>


class CachePolicy {
    private:

    public:
    virtual ~CachePolicy() = default;

    virtual void OnInsert(std::string) = 0;  // New key added.
    virtual void OnPut(std::string) = 0; // Existing key updated.
    virtual void OnGet(std::string) = 0;  // GET happened.
    virtual void OnRemove(std::string) = 0;// Key removed from the cache
   virtual std::string GetVictime() = 0 ;
   virtual std::string GetName() = 0 ; // "FIFO" OR "LRU"

};
#pragma once
#include<string>
#include<vector>


class CachePolicy {
    private:

    public:
    virtual ~CachePolicy() = default;

    virtual void OnInsert(const std::string&) = 0;  // New key added.
    virtual void OnPut(const std::string&) = 0; // Existing key updated.
    virtual void OnGet(const std::string&, bool) = 0;  // GET happened.
    virtual void OnRemove(const std::string&) = 0;// Key removed from the cache
    virtual void Clear() = 0;

    virtual std::vector<std::string> GetOrder() = 0; 
   virtual std::string GetVictime() = 0 ;
   virtual std::string GetName() = 0 ; // "FIFO" OR "LRU"

};
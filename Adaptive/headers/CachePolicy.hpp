#pragma once
#include<string>


class CachePolicy {
    private:

    public:

    void OnInsert(std::string);  // New key added.
    void OnPut(std::string); // Existing key updated.
    void OnGet(std::string);  // GET happened.
    void OnRemove(std::string);// Key removed from the cache
    std::string GetVictime() ;

};
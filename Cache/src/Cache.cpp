#pragma once
#include<iostream>
#include"../headers/Cache.hpp"
using namespace std;


Cache::Cache(int capacoty, std::unique_ptr<CachePolicy> policy) : capacity(capacity), Policy(std::move(policy)){}

PutResult Cache::Put(string key, int val){
        PutResult resoult;

        auto it = data.find(key);

        if(it != data.end()) {

            it->second = val;
            Policy->OnPut(key);
            resoult.Update = true;    
            return resoult; 
           }

        if(data.size() >= capacity){
            
            string Victim = Policy->GetVictime();
            data.erase(Victim);
            Policy->OnRemove(Victim);
            states.RecordEviction();
            resoult.Evicted = true;
            resoult.EvictedKey = Victim;
    }

    data[key] = val;
    Policy->OnInsert(key);
    return resoult;
}
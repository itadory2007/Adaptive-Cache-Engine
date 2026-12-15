#pragma once
#include<iostream>
#include"../headers/Cache.hpp"
using namespace std;


Cache::Cache(int capacity, std::unique_ptr<CachePolicy> policy) : capacity(capacity), Policy(std::move(policy)){}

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

int Cache::Get(string key){

    auto it = data.find(key);

    if(it == data.end()){
        states.RecordMiss();
        Policy->OnGet(key, false);

        return -1;
    }

    states.RecordHit();
    Policy->OnGet(key, true);
    return it->second;
}


bool Cache::Remove(string key){
    auto it = data.find(key);

    if(it == data.end()) return false;

    Policy->OnRemove(key);
    data.erase(it);
    return true;
}

void Cache::Display(){

    string name = Policy->GetName();

    cout << "[" << name << "] ";
    if (name == "LRU") 
        cout << "least recently used -> most recently used\n";
    else               
        cout << "oldest -> newest\n";

    vector<string> order = Policy->GetOrder();
    if(order.empty())  cout << "  (empty)\n";
    else {
        cout << "  ";

        for (int i = 0 ; i < order.size(); i++){
            if(i > 0) cout << ", ";
            cout << order[i] << "=" << data[order[i]];
        }
        cout << endl;
    }
    cout << "  size " << data.size() << "/" << capacity << "\n";
}   

void Cache::Clear()
{
    data.clear();
    Policy->Clear();
}

void Cache::SetPolicy(std::unique_ptr<CachePolicy> newpolicy){

    if(!newpolicy) return ;

    vector <string> order = Policy->GetOrder();
    for (const string & key : order){
        newpolicy->OnInsert(key);   
    }
    Policy = move(newpolicy);
}

CachePolicy& Cache::GetPolicy()
{
    return *Policy;
}
 
CacheStats& Cache::GetStats()
{
    return states;
}
 
int Cache::GetCapacity()
{
    return capacity;
}
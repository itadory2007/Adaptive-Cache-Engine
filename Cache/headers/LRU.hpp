#pragma once

#include<string>
#include<unordered_map>
#include"CachePolicy.hpp"
#include"DoublyLinkedList.hpp"

class LRU : public CachePolicy{
     
    private:
        DoublyLinkedList list;
        std::unordered_map<std::string, Node*> nodes;

        void Touch(const std::string& key){
            auto it = nodes.find(key);
            if(it != nodes.end()) list.MoveToFront(it->second);
        }
        public:

        void OnInsert(const std::string&)override;
        void OnPut(const std::string&)override;
        void OnGet(const std::string&, bool)override;
        void OnRemove(const std::string&)override;
        void Clear() override;

        std::string GetVictime() override;
        std::vector<std::string> GetOrder()override;
        std::string GetName()override;


};
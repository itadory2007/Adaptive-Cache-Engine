#pragma once

#include<unordered_map>
#include"CachePolicy.hpp"
#include"DoublyLinkedList.hpp"

class FIFO : public CachePolicy{
    private:
        DoublyLinkedList list;
        std:: unordered_map<std::string, Node*> nodes;
    public:

    void OnInsert(const std::string&) override;
    void OnPut(const std::string&)override;
    void OnGet(const std::string&, bool)override;
    void Clear()override;

    void OnRemove(const std::string&)override;
    std::string GetVictime() override;
    std::vector<std::string>  GetOrder() override;

    std::string GetName() override;
};
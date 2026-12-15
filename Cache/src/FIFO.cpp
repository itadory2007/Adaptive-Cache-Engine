#include "../headers/FIFO.hpp"

using namespace std;

void FIFO::OnInsert(const string& key){

    if(nodes.find(key) != nodes.end()) return;

    nodes[key] = list.PushBack(key);

}

void FIFO::OnPut(const std::string&)
{
    // Existing key updated: FIFO keeps its original position.
}

void FIFO::OnGet(const std::string&, bool)
{
    // A GET (hit or miss) must not change the insertion order.
}

void FIFO::OnRemove(const string& key){

    auto it = nodes.find(key);
    if(it == nodes.end()) return;

    list.Remove(it->second);
    nodes.erase(it);
}

void FIFO::Clear()
{
    list.Clear();
    nodes.clear();
}

std::vector<std::string> FIFO::GetOrder()
{
    return list.ToVector();
}

std::string FIFO::GetName()
{
    return "FIFO";
}

std::string FIFO::GetVictime()
{
    Node* oldest = list.Front();

    if (oldest == nullptr)
        return "";

    return oldest->key;
}
#include "../headers/LRU.hpp"
#include <algorithm>

using namespace std;

void LRU::OnInsert(const std::string& key)
{
    auto it = nodes.find(key);
    if (it != nodes.end())
    {
        list.MoveToFront(it->second);   
        return;
    }
    nodes[key] = list.PushFront(key);   
}

void LRU::OnPut(const std::string& key)
{
    Touch(key);    
}

void LRU::OnGet(const std::string& key, bool hit)
{
    if (hit) Touch(key);   
}

void LRU::OnRemove(const std::string& key)
{
    auto it = nodes.find(key);
    if (it == nodes.end()) return;
 
    list.Remove(it->second);
    nodes.erase(it);
}

 
void LRU::Clear()
{
    list.Clear();
    nodes.clear();
}

string LRU::GetVictime()
{
    if (list.Empty()) return "";
    return list.Back()->key;
}

vector<string> LRU::GetOrder()
{
    std::vector<std::string> order = list.ToVector();   
    std::reverse(order.begin(), order.end());          
    return order;
}

std::string LRU::GetName()
{
    return "LRU";
}
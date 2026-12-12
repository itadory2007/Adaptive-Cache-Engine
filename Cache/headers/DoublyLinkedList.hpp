#pragma once
#include<string>
#include<vector>

struct Node {
    std::string key;
    Node* prev = nullptr;
    Node* next = nullptr;
};

class DoublyLinkedList{
    private:
    Node* head = nullptr;// sentinel
    Node* tail = nullptr;// sentinel
    
    void UnLink(Node* node){     // Detach a node from its neighbors (does not delete it)
        node->prev->next = node->next;
        node->next->prev = node->prev; 
    }

    void InsertAfter(Node* pos, Node*node){
        node->prev = pos;
        node->next = pos->next; 
        pos->next->prev = node;
        pos->next = node;
    }

        
    public:
    DoublyLinkedList();
    ~DoublyLinkedList();

    Node* PushFront(const std::string&);
    Node* PushBack(const std::string&);
    void MoveToFront(Node*);
    void Remove(Node*);
    bool Empty() const;

    Node* Front();
    Node* Back();

    // head ⇄ [A] ⇄ [B] ⇄ [C] ⇄ tail
    //         ↑           ↑
    //       Front        Back

    void Clear();

    std::vector<std::string> ToVector();  // All keys, front to back




};
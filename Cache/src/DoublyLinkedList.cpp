#include "../headers/DoublyLinkedList.hpp"
using namespace std;

DoublyLinkedList::DoublyLinkedList(){
    head = new Node;
    tail = new Node;

    head->next = tail;
    tail->prev = head;
}

DoublyLinkedList::~DoublyLinkedList(){
    Clear();
    delete head;
    delete tail;
}

Node* DoublyLinkedList::PushFront(const string& key){

    Node* node = new Node;
    node->key = key;

    InsertAfter(head, node);
    return node;    
}

Node* DoublyLinkedList::PushBack(const string& key){

    Node* node = new Node;
    node->key = key;

    InsertAfter(tail->prev, node);
    return node;
}
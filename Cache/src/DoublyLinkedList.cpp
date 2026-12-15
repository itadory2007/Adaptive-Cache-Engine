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

void DoublyLinkedList::MoveToFront(Node* node){

    if(node == nullptr or node == head or node->prev == head or node == tail) return ;

    UnLink(node);
    InsertAfter(head, node);
}

void DoublyLinkedList::Remove(Node* node){

    if (node == nullptr || node == head || node == tail) return;
 
    UnLink(node);
    delete node;
}

bool DoublyLinkedList::Empty() const
{
    return head->next == tail;
}
 
Node* DoublyLinkedList::Front()
{
    if (Empty()) return nullptr;
    return head->next;
}
 
Node* DoublyLinkedList::Back()
{
    if (Empty()) return nullptr;
    return tail->prev;
}

void DoublyLinkedList::Clear(){

    Node* node = head->next;

    while(node != tail){

        Node* next = node->next;
        delete node;
        node = next;
    }

    head->next = tail;
    tail->prev = head;
}

vector<string> DoublyLinkedList::ToVector(){

    vector<string> keys;

    for (Node* node = head->next ; node != tail ;node = node->next){
        keys.push_back(node->key);
    }
    return keys;
}
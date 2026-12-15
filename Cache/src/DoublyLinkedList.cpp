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

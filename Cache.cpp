#include "Cache.h"
#include <iostream>
using namespace std;


Cache::Cache(int cap) {
    if(cap > 0)
        capacity = cap;
    else
        capacity = 0;

    size = 0;
    hits = 0;
    misses = 0;

    front = nullptr;
    rear = nullptr;
}


Cache::~Cache() {
    Node *temp;

    while(front != nullptr) {
        temp = front;
        front = front->next;
        delete temp;
    }

    rear = nullptr;
}


void Cache::insert(int k, int v) {

    if(capacity <= 0)
        return;

    Node *newnode = new Node;

    newnode->key = k;
    newnode->value = v;
    newnode->next = nullptr;

    if(size == capacity) {

        Node *temp = front;

        front = front->next;

        delete temp;

        size--;

        if(front == nullptr)
            rear = nullptr;
    }

    if(front == nullptr) {
        front = newnode;
        rear = newnode;
    }
    else {
        rear->next = newnode;
        rear = newnode;
    }

    size++;
}


void Cache::display() {

    Node *temp = front;

    while(temp != nullptr) {

        cout << "key is: " << temp->key
             << " value is: " << temp->value << endl;

        temp = temp->next;
    }
}
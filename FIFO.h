#ifndef FIFO_H
#define FIFO_H

#include "Cache.h"

class FIFO {
private:
    vector<Node*> table;
    DoublyLinkedList list;

    int capacity;
    int size;
    int hits;
    int misses;

    int hashFunction(string key);
    Node* findNode(string key);
    void removeOldest();

public:
    FIFO(int cap);
    ~FIFO();

    bool put(string key, string value);
    bool get(string key, string& value);
    bool remove(string key);

    void display();
    void clear();
};

#endif
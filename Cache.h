#ifndef CACHE_H
#define CACHE_H

#include <iostream>
#include <string>
#include <vector>

class Policy;

struct Node{
    std::string key, value;

    // LRU links
    Node* prev;
    Node* next;

    // FIFO links
    Node* prevFIFO;
    Node* nextFIFO;

    // Hash Table link
    Node* nextHash;

    Node(std::string k, std::string v){
        key = k;
        value = v;

        prev = nullptr;
        next = nullptr;

        prevFIFO = nullptr;
        nextFIFO = nullptr;

        nextHash = nullptr;
    }
};

class DoublyLinkedList{
public:
    Node* head;
    Node* tail;

    DoublyLinkedList();

    void pushFront(Node* node);
    void remove(Node* node);

    void clear();
    void display();

    DoublyLinkedList(const DoublyLinkedList&) = delete;
    DoublyLinkedList& operator=(const DoublyLinkedList&) = delete;

    void moveToFront(Node* node);
};

class Cache{
private:
    std::vector<Node*> table;

    // LRU list
    DoublyLinkedList list;

    // FIFO list
    Node* fifoHead;
    Node* fifoTail;

    int capacity;
    int size;
    int hits;
    int misses;
    int evictions;

    Policy* policy = nullptr;

    int hashFunction(std::string key);
    Node* findNode(std::string key);

public:
    Cache(int cap);
    ~Cache();

    bool put(std::string key, std::string value);
    bool get(std::string key, std::string& value);
    bool remove(std::string key);
    bool removeNode(Node* node);

    void display();
    void clear();

    Node* getOldestNode();
    Node* getOldestFifoNode();

    void moveToFront(Node* node);
    void setPolicy(Policy* p);

    int getHits() const;
    int getMisses() const;
    int getEvictions() const;
    int getSize() const;
    int getCapacity() const;
};

#endif

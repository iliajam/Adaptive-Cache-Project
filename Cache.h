#ifndef CACHE_H
#define CACHE_H

#include <iostream>
#include <string>
#include <vector>
class Policy;

struct Node{
    std::string key, value;
    Node* prev;
    Node* next;
    Node* nextHash;
    Node(std::string k, std::string v){
        key = k;
        value = v;
        prev = nullptr;
        next = nullptr;
        nextHash = nullptr;
    }
};

class DoublyLinkedList{
public:
    Node* head;
    Node* tail;

    DoublyLinkedList();

    void pushBack(Node* node);
    void remove(Node* node);

    void clear();
    void display();

    DoublyLinkedList(const DoublyLinkedList&) = delete;
    DoublyLinkedList& operator=(const DoublyLinkedList&) = delete;

    void moveToBack(Node* node);
};

class Cache{
private:
    std::vector<Node*> table;
    DoublyLinkedList list;

    int capacity;
    int size;
    int hits;
    int misses;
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
    void moveToBack(Node* node);
    void setPolicy(Policy* p);

    int getHits() const;
    int getMisses() const;
};

#endif
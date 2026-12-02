#include <iostream>
#include <string>
#include <vector>

struct Node{
    string key, value;
    Node* prev;
    Node* next;
    Node* nextHash;
    Node(string k, string v){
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
};

class Cache{
private:
    vector<Node*> table;
    DoublyLinkedList list;

    int capacity;
    int size;
    int hits;
    int misses;

    int hashFunction(string key);
    Node* findNode(string key);

public:
    Cache(int cap);
    ~Cache();

    bool put(string key, string value);
    bool get(string key, string& value);
    bool remove(string key);
    bool removeNode(Node* node);
    void display();
    void clear();
};

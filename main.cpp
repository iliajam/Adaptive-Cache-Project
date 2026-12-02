
#include <iostream>
#include <string>
#include <vector>
using namespace std;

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

    DoublyLinkedList(){
        head = nullptr;
        tail = nullptr;
    }

    void pushBack(Node* node){
        node->prev = tail;
        node->next = nullptr;
        if (tail != nullptr)
            tail->next = node;
        else
            head = node;
        tail = node;
    }

    void remove(Node* node){
        if (node->prev != nullptr)
            node->prev->next = node->next;
        else
            head = node->next;

        if (node->next != nullptr)
            node->next->prev = node->prev;
        else
            tail = node->prev;

        node->prev = nullptr;
        node->next = nullptr;
    }

    void clear(){
        Node* current = head;

        while (current != nullptr){
            Node* temp = current;
            current = current->next;
            delete temp;
        }
        head = nullptr;
        tail = nullptr;
    }

    void display(){
        Node* current = head;
        while (current != nullptr) {
            cout << current->key << ":"
                 << current->value << " ";

            current = current->next;
        }
        cout << '\n';
    }
};

class Cache{
private:
    vector<Node*> table;
    DoublyLinkedList list;

    int capacity;
    int size;
    int hits;
    int misses;

    int hashFunction(string key){
        unsigned long long hash = 0;
        for (char c : key)
            hash = hash * 31 + c;
        return hash % table.size();
    }

    Node* findNode(string key) {
        int index = hashFunction(key);
        Node* current = table[index];

        while (current != nullptr) {
            if (current->key == key)
                return current;
            current = current->nextHash;
        }
        return nullptr;
    }

public:
    Cache(int cap){
        capacity = cap;
        size = 0;
        hits = 0;
        misses = 0;

        table.resize(cap * 2 + 1, nullptr);
    }

    ~Cache(){
        clear();
    }

    bool put(string key, string value){
        Node* node = findNode(key);
        if (node != nullptr) {
            node->value = value;
            return true;
        }
        if (size >= capacity)
            return false;

        int index = hashFunction(key);
        Node* newNode = new Node(key, value);

        newNode->nextHash = table[index];
        table[index] = newNode;

        list.pushBack(newNode);
        size++;
        return true;
    }

    bool get(string key, string& value){
        Node* node = findNode(key);
        if (node == nullptr) {
            misses++;
            return false;
        }
        hits++;
        value = node->value;
        return true;
    }

    bool remove(string key){
        int index = hashFunction(key);
        Node* current = table[index];
        Node* previous = nullptr;
        while (current != nullptr) {
            if (current->key == key) {
                if (previous == nullptr)
                    table[index] = current->nextHash;
                else
                    previous->nextHash = current->nextHash;

                list.remove(current);
                delete current;

                size--;
                return true;
            }
            previous = current;
            current = current->nextHash;
        }
        return false;
    }

    void display(){
        list.display();
    }

    void clear(){
        list.clear();

        for (int i = 0; i < (int)table.size(); i++)
            table[i] = nullptr;

        size = 0;
        hits = 0;
        misses = 0;
    }
};

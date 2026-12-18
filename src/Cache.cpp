#include "../include/Cache.h"
#include "../include/Fifo_Lru.h"
#include <stdexcept>

using namespace std;

DoublyLinkedList::DoublyLinkedList(){
    head = nullptr;
    tail = nullptr;
}

void DoublyLinkedList::pushFront(Node* node){
    node->prev = nullptr;
    node->next = head;

    if(head != nullptr)
        head->prev = node;
    else
        tail = node;

    head = node;
}

void DoublyLinkedList::remove(Node* node){
    if(node->prev != nullptr)
        node->prev->next = node->next;
    else
        head = node->next;

    if(node->next != nullptr)
        node->next->prev = node->prev;
    else
        tail = node->prev;

    node->prev = nullptr;
    node->next = nullptr;
}

void DoublyLinkedList::clear(){
    Node* current = head;

    while(current != nullptr){
        Node* temp = current;
        current = current->next;
        delete temp;
    }

    head = nullptr;
    tail = nullptr;
}

void DoublyLinkedList::display(){
    Node* current = head;

    while(current != nullptr){
        cout << current->key << ":"
             << current->value << " ";

        current = current->next;
    }

    cout << '\n';
}

void DoublyLinkedList::moveToFront(Node* node){
    if(node == nullptr || node == head)
        return;

    remove(node);
    pushFront(node);
}

// --------------------------------------------------

int Cache::hashFunction(string key){
    unsigned long long hash = 0;

    for(char c : key)
        hash = hash * 31 + c;

    return hash % table.size();
}

Node* Cache::findNode(string key){
    int index = hashFunction(key);
    Node* current = table[index];

    while(current != nullptr){
        if(current->key == key)
            return current;

        current = current->nextHash;
    }

    return nullptr;
}

// --------------------------------------------------

Cache::Cache(int cap){
    if(cap <= 0)
        throw invalid_argument("Capacity must be positive");

    capacity = cap;
    size = 0;
    hits = 0;
    misses = 0;
    evictions = 0;

    fifoHead = nullptr;
    fifoTail = nullptr;

    table.resize(cap * 2 + 1, nullptr);
}

Cache::~Cache(){
    clear();
}

// --------------------------------------------------

bool Cache::put(string key, string value){
    Node* node = findNode(key);

    // Existing key
    if(node != nullptr){
        node->value = value;

        // Update LRU order only
        list.moveToFront(node);

        return true;
    }

    // Cache is full
    if(size >= capacity){
        if(!policy)
            return false;

        Node* victim = policy->vic(*this);

        if(victim == nullptr || !removeNode(victim))
            return false;

        evictions++;
    }

    // Create new node
    int index = hashFunction(key);

    Node* newNode = new Node(key, value);

    // Insert into Hash Table
    newNode->nextHash = table[index];
    table[index] = newNode;

    // Insert into LRU list
    list.pushFront(newNode);

    // Insert into FIFO list
    newNode->prevFIFO = fifoTail;

    if(fifoTail != nullptr)
        fifoTail->nextFIFO = newNode;
    else
        fifoHead = newNode;

    fifoTail = newNode;

    size++;

    return true;
}

// --------------------------------------------------

bool Cache::get(string key, string& value){
    Node* node = findNode(key);

    if(node == nullptr){
        misses++;
        return false;
    }

    hits++;
    value = node->value;

    // Always update LRU history,
    // regardless of the active policy.
    list.moveToFront(node);

    return true;
}

// --------------------------------------------------

bool Cache::remove(string key){
    Node* node = findNode(key);

    if(node == nullptr)
        return false;

    return removeNode(node);
}

// --------------------------------------------------

bool Cache::removeNode(Node* node){
    if(node == nullptr)
        return false;

    int index = hashFunction(node->key);

    Node* current = table[index];
    Node* previous = nullptr;

    // Remove from Hash Table
    while(current != nullptr){
        if(current == node){

            if(previous == nullptr)
                table[index] = current->nextHash;
            else
                previous->nextHash = current->nextHash;

            // Remove from LRU list
            list.remove(node);

            // Remove from FIFO list
            if(node->prevFIFO != nullptr)
                node->prevFIFO->nextFIFO = node->nextFIFO;
            else
                fifoHead = node->nextFIFO;

            if(node->nextFIFO != nullptr)
                node->nextFIFO->prevFIFO = node->prevFIFO;
            else
                fifoTail = node->prevFIFO;

            delete node;

            size--;

            return true;
        }

        previous = current;
        current = current->nextHash;
    }

    return false;
}

// --------------------------------------------------

void Cache::display() {
    cout << "LRU Order (Oldest -> Newest): ";

    Node* current = list.head;

    while (current != nullptr) {
        cout << current->key << ":" << current->value << " ";
        current = current->next;
    }

    cout << '\n';

    cout << "FIFO Order (Oldest -> Newest): ";

    current = fifoHead;

    while (current != nullptr) {
        cout << current->key << ":" << current->value << " ";
        current = current->nextFIFO;
    }

    cout << '\n';
}

void Cache::clear(){
    list.clear();

    for(int i = 0; i < (int)table.size(); i++)
        table[i] = nullptr;

    fifoHead = nullptr;
    fifoTail = nullptr;

    size = 0;
    hits = 0;
    misses = 0;
    evictions = 0;
}

// --------------------------------------------------

Node* Cache::getOldestNode(){
    return list.tail;
}

Node* Cache::getOldestFifoNode(){
    return fifoHead;
}

void Cache::moveToFront(Node* node){
    list.moveToFront(node);
}

void Cache::setPolicy(Policy* p){
    policy = p;
}

// --------------------------------------------------

int Cache::getHits() const{
    return hits;
}

int Cache::getMisses() const{
    return misses;
}

int Cache::getEvictions() const{
    return evictions;
}

int Cache::getSize() const{
    return size;
}

int Cache::getCapacity() const{
    return capacity;
}

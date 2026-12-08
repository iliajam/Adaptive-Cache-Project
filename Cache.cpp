#include "Cache.h"
#include "Fifo&Lru.h"
#include <stdexcept>
using namespace std;

DoublyLinkedList::DoublyLinkedList(){
    head = nullptr;
    tail = nullptr;
}

void DoublyLinkedList::pushBack(Node* node){
    node->prev = tail;
    node->next = nullptr;
    if (tail != nullptr)
        tail->next = node;
    else
        head = node;
    tail = node;
}

void DoublyLinkedList::remove(Node* node){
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

void DoublyLinkedList::clear(){
    Node* current = head;

    while (current != nullptr) {
        Node* temp = current;
        current = current->next;
        delete temp;
    }
    head = nullptr;
    tail = nullptr;
}

void DoublyLinkedList::display(){
    Node* current = head;
    while (current != nullptr) {
        cout << current->key << ":"
            << current->value << " ";
        current = current->next;
    }
    cout << '\n';
}

void DoublyLinkedList::moveToBack(Node* node){
    if(node == nullptr || node == tail)
        return;
    remove(node);
    pushBack(node);
}
// ------------------------------------------------------------------------
int Cache::hashFunction(string key){
    unsigned long long hash = 0;
    for (char c : key)
        hash = hash * 31 + c;
    return hash % table.size();
}

Node* Cache::findNode(string key) {
    int index = hashFunction(key);
    Node* current = table[index];

    while (current != nullptr) {
        if (current->key == key)
            return current;
        current = current->nextHash;
    }
    return nullptr;
}

Cache::Cache(int cap){
    if(cap <= 0)
        throw invalid_argument("Capacity must be positivee");

    capacity = cap;
    size = 0;
    hits = 0;
    misses = 0;

    table.resize(cap * 2 + 1, nullptr);
}

Cache::~Cache(){
    clear();
}

bool Cache::put(string key, string value){
    Node* node = findNode(key);
    if (node != nullptr) {
        node->value = value;
        return true;
    }
    if (size >= capacity){
        if(!policy)
            return false;
        Node* victim = policy->vic(*this);
        removeNode(victim);
    }

    int index = hashFunction(key);
    Node* newNode = new Node(key, value);

    newNode->nextHash = table[index];
    table[index] = newNode;

    list.pushBack(newNode);
    size++;
    return true;
}

bool Cache::get(string key, string& value){
    Node* node = findNode(key);
    if (node == nullptr) {
        misses++;
        return false;
    }
    hits++;
    value = node->value;

    if(policy)
        policy->onGet(node, *this);
    return true;
}

bool Cache::remove(string key){
    Node* node = findNode(key);
    if (node == nullptr)
        return false;
    return removeNode(node);
}

void Cache::display(){
    list.display();
}

void Cache::clear(){
    list.clear();

    for (int i = 0; i < (int)table.size(); i++)
        table[i] = nullptr;

    size = 0;
    hits = 0;
    misses = 0;
}

bool Cache::removeNode(Node* node){
    if (node == nullptr)
        return false;

    int index = hashFunction(node->key);
    Node* current = table[index];
    Node* previous = nullptr;
    while (current != nullptr) {
        if (current == node) {
            if (previous == nullptr)
                table[index] = current->nextHash;
            else
                previous->nextHash = current->nextHash;

            list.remove(node);
            delete node;

            size--;
            return true;
        }
        previous = current;
        current = current->nextHash;
    }
    return false;
}

Node* Cache::getOldestNode(){
    return list.head;
}

void Cache::moveToBack(Node* node){
    list.moveToBack(node);
}

void Cache::setPolicy(Policy* p){
    this->policy = p;
}

int Cache::getHits() const{
    return hits;
}

int Cache::getMisses() const{
    return misses;
}
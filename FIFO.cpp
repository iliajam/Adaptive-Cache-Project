#include "FIFO.h"

using namespace std;

FIFO::FIFO(int cap) {

    capacity = (cap > 0) ? cap : 0;

    size = 0;
    hits = 0;
    misses = 0;

    table.resize(capacity * 2 + 1, nullptr);
}

int FIFO::hashFunction(string key) {

    unsigned long long hash = 0;

    for (char c : key)
        hash = hash * 31 + c;

    return hash % table.size();
}

Node* FIFO::findNode(string key) {

    int index = hashFunction(key);

    Node* current = table[index];

    while (current != nullptr) {

        if (current->key == key)
            return current;

        current = current->nextHash;
    }

    return nullptr;
}

void FIFO::removeOldest() {

    if (list.head == nullptr)
        return;

    Node* oldest = list.head;

    int index = hashFunction(oldest->key);

    Node* current = table[index];
    Node* previous = nullptr;

    while (current != nullptr) {

        if (current == oldest) {

            if (previous == nullptr)
                table[index] = current->nextHash;
            else
                previous->nextHash = current->nextHash;

            break;
        }

        previous = current;
        current = current->nextHash;
    }

    list.remove(oldest);

    delete oldest;

    size--;
}

bool FIFO::put(string key, string value) {

    Node* node = findNode(key);

    if (node != nullptr) {
        node->value = value;
        return true;
    }

    if (capacity == 0)
        return false;

    if (size >= capacity)
        removeOldest();

    int index = hashFunction(key);

    Node* newNode = new Node(key, value);

    newNode->nextHash = table[index];
    table[index] = newNode;

    list.pushBack(newNode);

    size++;

    return true;
}

bool FIFO::get(string key, string& value) {

    Node* node = findNode(key);

    if (node == nullptr) {
        misses++;
        return false;
    }

    hits++;

    value = node->value;

    return true;
}

bool FIFO::remove(string key) {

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

void FIFO::display() {
    list.display();
}

void FIFO::clear() {

    list.clear();

    for (int i = 0; i < (int)table.size(); i++)
        table[i] = nullptr;

    size = 0;
    hits = 0;
    misses = 0;
}

FIFO::~FIFO() {
    clear();
}
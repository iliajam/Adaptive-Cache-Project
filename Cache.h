#ifndef CACHE_H
#define CACHE_H

#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct Node {
    string key, value;
    Node* prev;
    Node* next;
    Node* nextHash;

    Node(string k, string v) {
        key = k;
        value = v;
        prev = nullptr;
        next = nullptr;
        nextHash = nullptr;
    }
};

class DoublyLinkedList {
public:
    Node* head;
    Node* tail;

    DoublyLinkedList() {
        head = nullptr;
        tail = nullptr;
    }

    void pushBack(Node* node) {
        node->prev = tail;
        node->next = nullptr;

        if (tail != nullptr)
            tail->next = node;
        else
            head = node;

        tail = node;
    }

    void remove(Node* node) {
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

    void clear() {
        Node* current = head;

        while (current != nullptr) {
            Node* temp = current;
            current = current->next;
            delete temp;
        }

        head = nullptr;
        tail = nullptr;
    }

    void display() {
        Node* current = head;

        while (current != nullptr) {
            cout << current->key << ":"
                 << current->value << " ";

            current = current->next;
        }

        cout << '\n';
    }
};

#endif
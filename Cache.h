#ifndef CACHE_H
#define CACHE_H

class Node {
    public:
        int key;
        int value;
        Node *next;
};

class Cache {
    private:
        int capacity;
        int size;
        int hits;
        int misses;

        Node *front;
        Node *rear;

    public:
        Cache(int cap);
        void insert(int k, int v);
        void display();
        ~Cache();
};

#endif
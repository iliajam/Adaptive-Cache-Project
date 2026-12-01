#ifndef CACHE_H
#define CACHE_H

class Cache {
    private:
        int capacity;
        int size;
        int front;
        int hits;
        int misses;
        int *key;
        int *value;



    public:
        Cache(int cap);
        void insert(int key, int value);
        ~Cache();
        void display();

};

#endif
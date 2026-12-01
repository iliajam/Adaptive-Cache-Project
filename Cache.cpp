#include "Cache.h"
#include <iostream>
using namespace std;


Cache::Cache(int cap) {
    capacity = cap;
    size=0;
    hits =0;
    misses = 0;
    front=0;

    key = new int[capacity];
    value = new int[capacity];
}

Cache::~Cache() {
    delete []key;
    delete []value;
}

void Cache::insert(int k, int v) {
    if(size<capacity) {
        key[size] = k;
        value[size]= v;
        size++;
    }else {
        key[front]=k;
        value[front]=v;
        front = (front+1)%capacity;
    }

}

void Cache::display() {
    for(int i=0; i<size; i++) {
        int index = (front+i)%capacity;
        cout<<"key is: "<<key[index] << "value is:"<<value[index]<<endl;
    }
}
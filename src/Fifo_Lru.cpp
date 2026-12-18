#include "Fifo_Lru.h"
#include "Cache.h"

Node* Fifo::vic(Cache& cache){
    return cache.getOldestFifoNode();
}

Node* Lru::vic(Cache& cache){
    return cache.getOldestNode();
}

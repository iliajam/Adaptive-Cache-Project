#include "Fifo_Lru.h"
#include "Cache.h"

void Fifo::onGet(Node* node, Cache& cache){}
Node* Fifo::vic(Cache& cache){return cache.getOldestNode();}

void Lru::onGet(Node* node, Cache& cache){cache.moveToBack(node);}
Node* Lru::vic(Cache& cache){return cache.getOldestNode();}
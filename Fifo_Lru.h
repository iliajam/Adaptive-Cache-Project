#ifndef FIFO_LRU_H
#define FIFO_LRU_H

struct Node;
class Cache;

class Policy{
public:
    virtual void onGet(Node* node, Cache& cache) = 0;
    virtual Node* vic(Cache& cache) = 0;
};

class Fifo : public Policy{
    void onGet(Node* node, Cache& cache) override;
    Node* vic(Cache& cache) override;
};

class Lru : public Policy{
    void onGet(Node* node, Cache& cache) override;
    Node* vic(Cache& cache) override;
};

#endif
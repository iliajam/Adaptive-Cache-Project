#ifndef FIFO_LRU_H
#define FIFO_LRU_H

struct Node;
class Cache;

class Policy{
public:
    virtual ~Policy() = default;
    virtual Node* vic(Cache& cache) = 0;
};

class Fifo : public Policy{
    Node* vic(Cache& cache) override;
};

class Lru : public Policy{
    Node* vic(Cache& cache) override;
};

#endif

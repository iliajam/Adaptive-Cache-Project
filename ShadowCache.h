#ifndef SHADOW_CACHE_H
#define SHADOW_CACHE_H

#include "Cache.h" 
#include "Fifo_Lru.h"
#include <string> 

enum class ReplacementType{
    FIFO , 
    LRU 
};

class ShadowCh{
    public : 
        ShadowCh(int capacity , ReplacementType type) ;
        bool access(const std::string& key) ; 
        void clear() ;
        int getHits() const ; 
        int getMisses() const ;
    private : 
        Fifo fifoPolicy ; 
        Lru lruPolicy ; 
        Cache cache ; 
};

#endif 
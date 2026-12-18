#include "../include/ShadowCache.h"
using namespace std;

ShadowCh::ShadowCh(int capacity , ReplacementType type) : cache(capacity)
{
    if(type == ReplacementType::FIFO)
    {
        cache.setPolicy(&fifoPolicy) ;
    }
    else
    {
        cache.setPolicy(&lruPolicy) ;
    }
}

bool ShadowCh::access(const string& key)
{
    string value ; 
    if(cache.get(key , value))
    {
        return true ;
    }

    cache.put(key , "") ; 
    return false ;
}

void ShadowCh::clear() 
{
    cache.clear() ; 
}

int ShadowCh::getHits() const
{
    return cache.getHits() ; 
}

int ShadowCh::getMisses() const
{
    return cache.getMisses() ;
}
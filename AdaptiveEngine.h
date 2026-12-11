#ifndef ADAPTIVE_ENGINE_H
#define ADAPTIVE_ENGINE_H

#include "Cache.h"
#include "Fifo_Lru.h"
#include "RequestWindow.h"
#include "ShadowCache.h"
#include <string>

class AdaptiveEng{
    public : 
        AdaptiveEng(int capacity, int windowSize = 100,int evaluationInterval = 25);
        bool get(const std::string& key, std::string& value);
        bool put(const std::string& key, const std::string& value);
        bool remove(const std::string& key);
        void display();
        ReplacementType getCurrentPolicy() const;
        int getPolicyChanges() const;
    private : 
        Fifo fifoPolicy;
        Lru lruPolicy;
        Cache mainCache;
        ShadowCh fifoShadow;
        ShadowCh lruShadow;
        ReqWindow requestWindow;
        ReplacementType currentPolicy;

        int totalGets;
        int evaluationInterval;
        int policyChanges;

        void evaluatePolicy();

};


#endif
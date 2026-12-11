#include "AdaptiveEngine.h"
#include <stdexcept>
using namespace std ;

AdaptiveEng::AdaptiveEng(int capacity, int windowSize,int evaluationInterval)
    : mainCache(capacity),
      fifoShadow(capacity, ReplacementType::FIFO),
      lruShadow(capacity, ReplacementType::LRU),
      requestWindow(windowSize),
      currentPolicy(ReplacementType::FIFO),
      totalGets(0),
      evaluationInterval(evaluationInterval),
      policyChanges(0)
{
    if (evaluationInterval <= 0)
    {
        throw invalid_argument("Evaluation interval must be positive");
    }
    mainCache.setPolicy(&fifoPolicy);
}

bool AdaptiveEng::get(const string& key , string& value)
{
    bool found = mainCache.get(key , value) ; 
    requestWindow.addRequest(key) ;
    totalGets++ ; 
    if(totalGets == requestWindow.getsize() ||
        (totalGets > requestWindow.getsize() && (totalGets - requestWindow.getsize()) % evaluationInterval == 0))
        {
            evaluatePolicy() ; 
        }
    
    return found ; 
}

bool AdaptiveEng::put(const std::string& key, const std::string& value)
{
    return mainCache.put(key, value);
}

bool AdaptiveEng::remove(const std::string& key)
{
    return mainCache.remove(key);
}

void AdaptiveEng::evaluatePolicy() 
{
    fifoShadow.clear() ; 
    lruShadow.clear() ; 

    vector<string> request = requestWindow.getRequests() ; 
    for(const string& key : request)
    {
        fifoShadow.access(key); 
        lruShadow.access(key) ; 
    }
    int fifoHits = fifoShadow.getHits() ;  
    int lruHits = lruShadow.getHits() ; 
    ReplacementType selectedPolicy = currentPolicy ;
    if(fifoHits > lruHits)
    {
        selectedPolicy = ReplacementType::FIFO ; 
    }   
    else if(lruHits > fifoHits)
    {
        selectedPolicy = ReplacementType::LRU ;
    }
    if(selectedPolicy != currentPolicy)
    {
        currentPolicy = selectedPolicy ; 
        policyChanges++ ; 
        if(currentPolicy == ReplacementType::FIFO)
        {
            mainCache.setPolicy(&fifoPolicy); 
        }
        else
        {
            mainCache.setPolicy(&lruPolicy) ;
        }
    }
}

void AdaptiveEng::display()
{
    mainCache.display();
}

ReplacementType AdaptiveEng::getCurrentPolicy() const
{
    return currentPolicy;
}

int AdaptiveEng::getPolicyChanges() const
{
    return policyChanges;
}


#include "../include/AdaptiveEngine.h"
#include <stdexcept>
#include <vector>
using namespace std;

AdaptiveEng::AdaptiveEng(int capacity, int windowSize, int evaluationInterval)
    : mainCache(capacity),
      fifoShadow(capacity, ReplacementType::FIFO),
      lruShadow(capacity, ReplacementType::LRU),
      requestWindow(windowSize),
      currentPolicy(ReplacementType::FIFO),
      totalGets(0),
      evaluationInterval(evaluationInterval),
      policyChanges(0),
      adaptiveMode(true)
{
    if (evaluationInterval <= 0)
        throw invalid_argument("Evaluation interval must be positive");

    mainCache.setPolicy(&fifoPolicy);
}

bool AdaptiveEng::get(const string& key, string& value)
{
    bool found = mainCache.get(key, value);
    requestWindow.addRequest(key);
    totalGets++;

    if (adaptiveMode &&
        (totalGets == requestWindow.getsize() ||
         (totalGets > requestWindow.getsize() &&
          (totalGets - requestWindow.getsize()) % evaluationInterval == 0)))
    {
        evaluatePolicy();
    }

    return found;
}

bool AdaptiveEng::put(const string& key, const string& value)
{
    return mainCache.put(key, value);
}

bool AdaptiveEng::remove(const string& key)
{
    return mainCache.remove(key);
}

void AdaptiveEng::evaluatePolicy()
{
    fifoShadow.clear();
    lruShadow.clear();

    vector<string> requests = requestWindow.getRequests();
    for (const string& key : requests) {
        fifoShadow.access(key);
        lruShadow.access(key);
    }

    int fifoHits = fifoShadow.getHits();
    int lruHits = lruShadow.getHits();
    ReplacementType selectedPolicy = currentPolicy;

    if (fifoHits > lruHits)
        selectedPolicy = ReplacementType::FIFO;
    else if (lruHits > fifoHits)
        selectedPolicy = ReplacementType::LRU;

    if (selectedPolicy != currentPolicy) {
        currentPolicy = selectedPolicy;
        policyChanges++;
        mainCache.setPolicy(currentPolicy == ReplacementType::FIFO
                                 ? static_cast<Policy*>(&fifoPolicy)
                                 : static_cast<Policy*>(&lruPolicy));
    }
}

void AdaptiveEng::display()
{
    mainCache.display();
}

void AdaptiveEng::clear()
{
    mainCache.clear();
    fifoShadow.clear();
    lruShadow.clear();
    requestWindow.clear();
    totalGets = 0;
    policyChanges = 0;
}

void AdaptiveEng::setManualPolicy(ReplacementType policy)
{
    adaptiveMode = false;
    currentPolicy = policy;
    mainCache.setPolicy(policy == ReplacementType::FIFO
                            ? static_cast<Policy*>(&fifoPolicy)
                            : static_cast<Policy*>(&lruPolicy));
}

void AdaptiveEng::setAdaptiveMode()
{
    adaptiveMode = true;
}

bool AdaptiveEng::isAdaptiveMode() const { return adaptiveMode; }
ReplacementType AdaptiveEng::getCurrentPolicy() const { return currentPolicy; }
int AdaptiveEng::getPolicyChanges() const { return policyChanges; }
int AdaptiveEng::getHits() const { return mainCache.getHits(); }
int AdaptiveEng::getMisses() const { return mainCache.getMisses(); }
int AdaptiveEng::getEvictions() const { return mainCache.getEvictions(); }
int AdaptiveEng::getSize() const { return mainCache.getSize(); }
int AdaptiveEng::getCapacity() const { return mainCache.getCapacity(); }
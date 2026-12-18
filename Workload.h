#ifndef WORKLOAD_H
#define WORKLOAD_H
#include "AdaptiveEngine.h"

#include <iostream>
#include <vector>
#include <string>

using namespace std;

class Workload {
public:

    static vector<string> repeatedHotSet(
        vector<string> keys,
        int requestCount
    );

    static vector<string> sequentialScan(
        int cacheCapacity,
        int scanCount,
        vector<string> hotSet
    );

    static vector<string> changingHotSet(
        vector<string> firstSet,
        vector<string> secondSet,
        int firstCount,
        int secondCount
    );
    static void run(const vector<string>& requests, AdaptiveEng& engine);
};

#endif
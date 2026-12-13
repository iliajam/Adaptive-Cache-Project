#include "Workload.h"

// 1. Repeated Hot Set

vector<string> Workload::repeatedHotSet(
    vector<string> keys,
    int requestCount
) {
    vector<string> requests;

    if (keys.empty() || requestCount <= 0)
        return requests;

    vector<int> pattern;

    if (keys.size() >= 4) {
        pattern = {0, 1, 2, 0, 1, 3};
    }
    else {
        for (int i = 0; i < keys.size(); i++)
            pattern.push_back(i);
    }

    for (int i = 0; i < requestCount; i++) {
        requests.push_back(keys[pattern[i % pattern.size()]]);
    }

    return requests;
}


// 2. Sequential Scan

vector<string> Workload::sequentialScan(
    int cacheCapacity,
    int scanCount,
    vector<string> hotSet
) {
    vector<string> requests;

    if (cacheCapacity <= 0 || scanCount <= 0)
        return requests;

    if (scanCount <= cacheCapacity)
        return requests;

    // First: Hot Set

    for (int i = 0; i < hotSet.size(); i++) {
        requests.push_back(hotSet[i]);
    }

    // Second: Sequential Scan

    for (int i = 0; i < scanCount; i++) {
        requests.push_back("SCAN_" + to_string(i));
    }

    // Third: Hot Set Again

    for (int i = 0; i < hotSet.size(); i++) {
        requests.push_back(hotSet[i]);
    }

    return requests;
}


// 3. Changing Hot Set

vector<string> Workload::changingHotSet(
    vector<string> firstSet,
    vector<string> secondSet,
    int firstCount,
    int secondCount
) {
    vector<string> requests;

    if (firstSet.empty() || secondSet.empty())
        return requests;

    if (firstCount <= 0 || secondCount <= 0)
        return requests;

    // First Hot Set

    for (int i = 0; i < firstCount; i++) {
        requests.push_back(
            firstSet[i % firstSet.size()]
        );
    }

    // Second Hot Set

    for (int i = 0; i < secondCount; i++) {
        requests.push_back(
            secondSet[i % secondSet.size()]
        );
    }

    return requests;
}

void Workload::run(const vector<string>& requests, AdaptiveEng& engine) {
    string value;

    for (const string& key : requests) {
        engine.get(key, value);
    }
}
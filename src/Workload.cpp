#include "../include/Workload.h"

vector<string> Workload::repeatedHotSet(vector<string> keys, int requestCount)
{
    vector<string> requests;

    if (keys.empty() || requestCount <= 0)
        return requests;

    vector<int> pattern;

    if (keys.size() >= 4)
        pattern = {0, 1, 2, 0, 1, 3};
    else {
        for (int i = 0; i < (int)keys.size(); i++)
            pattern.push_back(i);
    }

    for (int i = 0; i < requestCount; i++)
        requests.push_back(keys[pattern[i % pattern.size()]]);

    return requests;
}

vector<string> Workload::sequentialScan(
    int cacheCapacity,
    int scanCount,
    vector<string> hotSet)
{
    vector<string> requests;

    if (cacheCapacity <= 0 || scanCount <= 0 ||
        scanCount <= cacheCapacity)
        return requests;

    for (const string& key : hotSet)
        requests.push_back(key);

    for (int i = 0; i < scanCount; i++)
        requests.push_back("SCAN_" + to_string(i));

    for (const string& key : hotSet)
        requests.push_back(key);

    return requests;
}

vector<string> Workload::changingHotSet(
    vector<string> firstSet,
    vector<string> secondSet,
    int firstCount,
    int secondCount)
{
    vector<string> requests;

    if (firstSet.empty() || secondSet.empty() ||
        firstCount <= 0 || secondCount <= 0)
        return requests;

    const int pattern[] = {0, 1, 2, 0, 1, 3};

    for (int i = 0; i < firstCount; i++) {
        int index = firstSet.size() >= 4
            ? pattern[i % 6]
            : i % firstSet.size();

        requests.push_back(firstSet[index]);
    }

    for (int i = 0; i < secondCount; i++) {
        int index = secondSet.size() >= 4
            ? pattern[i % 6]
            : i % secondSet.size();

        requests.push_back(secondSet[index]);
    }

    return requests;
}

void Workload::run(
    const vector<string>& requests,
    AdaptiveEng& engine)
{
    string value;

    for (const string& key : requests) {
        if (!engine.get(key, value))
            engine.put(key, key);
    }
}
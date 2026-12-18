#include "include/AdaptiveEngine.h"
#include "include/Cache.h"
#include "include/Fifo_Lru.h"
#include "include/RequestWindow.h"
#include "include/ShadowCache.h"
#include "include/Workload.h"

#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;

static int testsPassed = 0;
static int testsFailed = 0;

static void check(bool condition, const char* expression, int line)
{
    if (condition) {
        testsPassed++;
    } else {
        testsFailed++;
        cerr << "FAILED at line " << line << ": "
             << expression << '\n';
    }
}

#define CHECK(expression) check((expression), #expression, __LINE__)

void testCacheBasics()
{
    Cache cache(2);
    string value;

    CHECK(cache.put("A", "100"));
    CHECK(cache.put("B", "200"));
    CHECK(cache.getSize() == 2);

    CHECK(cache.get("A", value));
    CHECK(value == "100");

    CHECK(!cache.get("missing", value));
    CHECK(cache.getHits() == 1);
    CHECK(cache.getMisses() == 1);

    CHECK(cache.put("A", "150"));
    CHECK(cache.getSize() == 2);

    CHECK(cache.get("A", value));
    CHECK(value == "150");

    CHECK(cache.remove("B"));
    CHECK(!cache.remove("B"));
    CHECK(cache.getSize() == 1);

    cache.clear();

    CHECK(cache.getSize() == 0);
    CHECK(cache.getHits() == 0);
    CHECK(cache.getMisses() == 0);
    CHECK(cache.getEvictions() == 0);
}

void testUpdateDoesNotEvict()
{
    Cache cache(2);
    Fifo fifo;
    cache.setPolicy(&fifo);

    string value;

    CHECK(cache.put("A", "1"));
    CHECK(cache.put("B", "2"));
    CHECK(cache.put("A", "updated"));

    CHECK(cache.getSize() == 2);
    CHECK(cache.getEvictions() == 0);
    CHECK(cache.get("A", value));
    CHECK(value == "updated");
}

void testFullCacheWithoutPolicy()
{
    Cache cache(1);

    CHECK(cache.put("A", "1"));
    CHECK(!cache.put("B", "2"));
    CHECK(cache.getSize() == 1);
    CHECK(cache.getEvictions() == 0);
}

void testHashCollisionRemoval()
{
    Cache cache(3);
    Fifo fifo;
    cache.setPolicy(&fifo);

    string value;

    CHECK(cache.put("A", "first"));
    CHECK(cache.put("H", "second"));

    CHECK(cache.get("A", value) && value == "first");
    CHECK(cache.get("H", value) && value == "second");

    CHECK(cache.remove("A"));
    CHECK(cache.get("H", value) && value == "second");
}

void testFifoPolicy()
{
    Cache cache(3);
    Fifo fifo;
    cache.setPolicy(&fifo);

    string value;

    CHECK(cache.put("A", "1"));
    CHECK(cache.put("B", "2"));
    CHECK(cache.put("C", "3"));

    CHECK(cache.get("A", value));
    CHECK(cache.put("D", "4"));

    CHECK(!cache.get("A", value));
    CHECK(cache.get("B", value));
    CHECK(cache.get("C", value));
    CHECK(cache.get("D", value));

    CHECK(cache.getEvictions() == 1);
}

void testLruPolicy()
{
    Cache cache(3);
    Lru lru;
    cache.setPolicy(&lru);

    string value;

    CHECK(cache.put("A", "1"));
    CHECK(cache.put("B", "2"));
    CHECK(cache.put("C", "3"));

    CHECK(cache.get("A", value));
    CHECK(cache.put("D", "4"));

    CHECK(cache.get("A", value));
    CHECK(!cache.get("B", value));
    CHECK(cache.get("C", value));
    CHECK(cache.get("D", value));

    CHECK(cache.getEvictions() == 1);
}

void testSwitchPolicyWhileFull()
{
    Cache cache(3);
    Fifo fifo;
    Lru lru;
    string value;

    cache.setPolicy(&fifo);

    CHECK(cache.put("A", "1"));
    CHECK(cache.put("B", "2"));
    CHECK(cache.put("C", "3"));
    CHECK(cache.get("A", value));

    cache.setPolicy(&lru);
    CHECK(cache.put("D", "4"));

    CHECK(cache.get("A", value));
    CHECK(!cache.get("B", value));
    CHECK(cache.get("C", value));
    CHECK(cache.get("D", value));
    CHECK(cache.getEvictions() == 1);
}

void testRequestWindow()
{
    ReqWindow window(3);

    CHECK(window.getsize() == 0);
    CHECK(!window.isFull());

    window.addRequest("A");
    window.addRequest("B");
    window.addRequest("C");

    CHECK(window.isFull());

    window.addRequest("D");

    vector<string> expected = {"B", "C", "D"};
    CHECK(window.getRequests() == expected);

    window.clear();

    CHECK(window.getsize() == 0);
    CHECK(window.getRequests().empty());
}

void testShadowCache()
{
    ShadowCh shadow(2, ReplacementType::LRU);

    CHECK(!shadow.access("A"));
    CHECK(shadow.access("A"));
    CHECK(!shadow.access("B"));

    CHECK(shadow.getHits() == 1);
    CHECK(shadow.getMisses() == 2);

    shadow.clear();

    CHECK(shadow.getHits() == 0);
    CHECK(shadow.getMisses() == 0);
}

void testAdaptiveMode()
{
    AdaptiveEng engine(3, 12, 3);

    vector<string> requests =
        Workload::repeatedHotSet({"A", "B", "C", "D"}, 120);

    Workload::run(requests, engine);

    CHECK(engine.getCurrentPolicy() == ReplacementType::LRU);
    CHECK(engine.getPolicyChanges() > 0);
    CHECK(engine.getHits() + engine.getMisses() == 120);

    engine.setManualPolicy(ReplacementType::FIFO);

    CHECK(!engine.isAdaptiveMode());
    CHECK(engine.getCurrentPolicy() == ReplacementType::FIFO);

    engine.setAdaptiveMode();
    CHECK(engine.isAdaptiveMode());

    engine.clear();

    CHECK(engine.getSize() == 0);
    CHECK(engine.getHits() == 0);
    CHECK(engine.getMisses() == 0);
    CHECK(engine.getEvictions() == 0);
}

void testAutoModeResumesAfterManualMode()
{
    AdaptiveEng engine(3, 12, 3);
    vector<string> requests =
        Workload::repeatedHotSet({"A", "B", "C", "D"}, 120);
    string value;

    engine.setManualPolicy(ReplacementType::FIFO);

    for (int i = 0; i < 30; i++) {
        if (!engine.get(requests[i], value))
            engine.put(requests[i], requests[i]);
    }

    CHECK(!engine.isAdaptiveMode());
    CHECK(engine.getCurrentPolicy() == ReplacementType::FIFO);
    CHECK(engine.getPolicyChanges() == 0);

    engine.setAdaptiveMode();

    for (int i = 30; i < (int)requests.size(); i++) {
        if (!engine.get(requests[i], value))
            engine.put(requests[i], requests[i]);
    }

    CHECK(engine.isAdaptiveMode());
    CHECK(engine.getCurrentPolicy() == ReplacementType::LRU);
    CHECK(engine.getPolicyChanges() > 0);
}

void testWorkloads()
{
    vector<string> repeated =
        Workload::repeatedHotSet({"A", "B", "C", "D"}, 30);

    CHECK(repeated.size() == 30);

    vector<string> scan =
        Workload::sequentialScan(3, 10, {"A", "B"});

    CHECK(scan.size() == 14);
    CHECK(scan.front() == "A");
    CHECK(scan.back() == "B");

    vector<string> changing =
        Workload::changingHotSet(
            {"A", "B", "C", "D"},
            {"E", "F", "G", "H"},
            20, 20
        );

    CHECK(changing.size() == 40);
    CHECK(changing[0] == "A");
    CHECK(changing[20] == "E");
}

void testInvalidArguments()
{
    bool caught = false;

    try {
        Cache invalidCache(0);
    }
    catch (const invalid_argument&) {
        caught = true;
    }
    CHECK(caught);

    caught = false;

    try {
        ReqWindow invalidWindow(0);
    }
    catch (const invalid_argument&) {
        caught = true;
    }
    CHECK(caught);

    caught = false;

    try {
        AdaptiveEng invalidEngine(3, 10, 0);
    }
    catch (const invalid_argument&) {
        caught = true;
    }
    CHECK(caught);
}

void testLruUpdateMovesToMostRecent()
{
    Cache cache(2);
    Lru lru;
    cache.setPolicy(&lru);

    string value;

    CHECK(cache.put("A", "1"));
    CHECK(cache.put("B", "2"));

    CHECK(cache.put("A", "updated"));

    CHECK(cache.put("C", "3"));

    CHECK(cache.get("A", value));
    CHECK(value == "updated");

    CHECK(!cache.get("B", value));
    CHECK(cache.get("C", value));

    CHECK(cache.getEvictions() == 1);
}

void testFifoUpdateDoesNotChangeOrder()
{
    Cache cache(2);
    Fifo fifo;
    cache.setPolicy(&fifo);

    string value;

    CHECK(cache.put("A", "1"));
    CHECK(cache.put("B", "2"));

    CHECK(cache.put("A", "updated"));

    CHECK(cache.put("C", "3"));

    CHECK(!cache.get("A", value));
    CHECK(cache.get("B", value));
    CHECK(cache.get("C", value));

    CHECK(cache.getEvictions() == 1);
}

void testCapacityOneAndReinsert()
{
    Cache cache(1);
    Fifo fifo;
    cache.setPolicy(&fifo);

    string value;

    CHECK(cache.put("A", "1"));
    CHECK(cache.put("B", "2"));

    CHECK(!cache.get("A", value));
    CHECK(cache.get("B", value));

    CHECK(cache.remove("B"));
    CHECK(cache.getSize() == 0);

    CHECK(cache.put("A", "new value"));
    CHECK(cache.get("A", value));
    CHECK(value == "new value");

    CHECK(cache.getSize() == 1);
}

void testRemoveHeadMiddleTail()
{
    Cache cache(4);
    Fifo fifo;
    cache.setPolicy(&fifo);

    string value;

    CHECK(cache.put("A", "1"));
    CHECK(cache.put("B", "2"));
    CHECK(cache.put("C", "3"));
    CHECK(cache.put("D", "4"));

    CHECK(cache.remove("A"));

    CHECK(cache.remove("C"));

    CHECK(cache.remove("D"));

    CHECK(cache.getSize() == 1);

    CHECK(cache.get("B", value));
    CHECK(value == "2");

    CHECK(!cache.get("A", value));
    CHECK(!cache.get("C", value));
    CHECK(!cache.get("D", value));

    CHECK(cache.remove("B"));
    CHECK(cache.getSize() == 0);
}

void testAdaptiveChangingHotSet()
{
    AdaptiveEng engine(3, 12, 3);

    vector<string> requests =
        Workload::changingHotSet(
            {"A", "B", "C", "D"},
            {"E", "F", "G", "H"},
            60,
            60
        );

    Workload::run(requests, engine);

    CHECK(requests.size() == 120);

    CHECK(engine.getHits() + engine.getMisses() == 120);
    CHECK(engine.getSize() <= engine.getCapacity());
    CHECK(engine.getSize() >= 0);
}

void testAdaptiveDifferentWindowSizes()
{
    AdaptiveEng smallWindow(3, 6, 2);
    AdaptiveEng largeWindow(3, 18, 6);

    vector<string> requests =
        Workload::changingHotSet(
            {"A", "B", "C", "D"},
            {"E", "F", "G", "H"},
            60,
            60
        );

    Workload::run(requests, smallWindow);
    Workload::run(requests, largeWindow);

    CHECK(smallWindow.getHits() + smallWindow.getMisses() == 120);
    CHECK(largeWindow.getHits() + largeWindow.getMisses() == 120);

    CHECK(smallWindow.getSize() <= 3);
    CHECK(largeWindow.getSize() <= 3);
}

int main()
{
    testCacheBasics();
    testUpdateDoesNotEvict();
    testFullCacheWithoutPolicy();
    testHashCollisionRemoval();
    testFifoPolicy();
    testLruPolicy();
    testSwitchPolicyWhileFull();
    testRequestWindow();
    testShadowCache();
    testAdaptiveMode();
    testAutoModeResumesAfterManualMode();
    testWorkloads();
    testInvalidArguments();
    testLruUpdateMovesToMostRecent();
    testFifoUpdateDoesNotChangeOrder();
    testCapacityOneAndReinsert();
    testRemoveHeadMiddleTail();
    testAdaptiveChangingHotSet();
    testAdaptiveDifferentWindowSizes();

    cout << "\nTests passed: " << testsPassed << '\n';
    cout << "Tests failed: " << testsFailed << '\n';

    if (testsFailed > 0) {
        cout << "Some automated tests failed.\n";
        return 1;
    }

    cout << "All automated tests passed successfully.\n";
    return 0;
}

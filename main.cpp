#include "include/AdaptiveEngine.h"
#include "include/Workload.h"
#include <cstdlib>
#include <cctype>
#include <ctime>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

static string policyName(ReplacementType p)
{
    return p == ReplacementType::FIFO ? "FIFO" : "LRU";
}

static vector<string> makeRequests(const string& type, int count, int capacity)
{
    if (type == "REPEATED")
        return Workload::repeatedHotSet({"A", "B", "C", "D"}, count);

    if (type == "SCAN")
        return Workload::sequentialScan(capacity, count, {"A", "B"});

    if (type == "CHANGING")
        return Workload::changingHotSet(
            {"A", "B", "C", "D"},
            {"E", "F", "G", "H"},
            count / 2,
            count - count / 2
    );

    if (type == "RANDOM") {
        vector<string> requests;
        const string keys[] = {"A", "B", "C", "D", "E", "F"};

        for (int i = 0; i < count; i++)
            requests.push_back(keys[rand() % 6]);

        return requests;
    }

    return {};
}

static void printStats(const string& label, const AdaptiveEng& engine)
{
    int total = engine.getHits() + engine.getMisses();

    cout << label
         << " | Size: " << engine.getSize()
         << "/" << engine.getCapacity()
         << " | Hits: " << engine.getHits()
         << " | Misses: " << engine.getMisses()
         << " | Hit Rate: ";

    if (total == 0) {
        cout << "N/A";
    }
    else {
        double rate = 100.0 * engine.getHits() / total;
        cout << rate << "%";
    }

    cout << " | Evictions: " << engine.getEvictions()
         << " | Policy: " << policyName(engine.getCurrentPolicy())
         << " | Changes: " << engine.getPolicyChanges()
         << '\n';
}

static void preload(AdaptiveEng& engine, int capacity)
{
    for (int i = 0; i < capacity; i++) {
        string key = "PRELOAD_" + to_string(i);
        engine.put(key, key);
    }
}

static bool readPositiveInt(const string& text, int& value)
{
    try {
        size_t position = 0;
        int number = stoi(text, &position);

        if (position != text.size() || number <= 0)
            return false;

        value = number;
        return true;
    }
    catch (const exception&) {
        return false;
    }
}

static void showHelp()
{
    cout << "Commands:\n"
         << " CREATE <capacity> [windowSize] [evaluationInterval]\n"
         << " PUT <key> <value> | GET <key> | REMOVE <key>\n"
         << " DISPLAY | STATS | MODE <FIFO|LRU|AUTO> | CLEAR\n"
         << " SEED <number> | REPLAY <REPEATED|SCAN|CHANGING|RANDOM> [count]\n"
         << " COMPARE <REPEATED|SCAN|CHANGING|RANDOM> [count] | HELP | EXIT\n";
}

int main()
{
    int capacity = 3;
    int windowSize = 100;
    int evaluationInterval = 25;

    unsigned int currentSeed = static_cast<unsigned int>(time(nullptr));
    srand(currentSeed);

    unique_ptr<AdaptiveEng> engine(
        new AdaptiveEng(capacity, windowSize, evaluationInterval)
    );

    string line;

    cout << "Adaptive Cache Engine. Type HELP for commands.\n";

    while (true) {
        cout << "> ";

        if (!getline(cin, line))
            break;

        stringstream input(line);
        string command;

        input >> command;

        if (command.empty())
            continue;

        for (char& c : command)
            c = static_cast<char>(toupper(static_cast<unsigned char>(c)));

        try {
            if (command == "EXIT") {
                break;
            }

            else if (command == "HELP") {
                showHelp();
            }

            else if (command == "CREATE") {
                string capText, winText, intervalText, extra;
                int cap, win = 100, interval = 25;

                if (!(input >> capText) || !readPositiveInt(capText, cap)) {
                    cout << "Usage: CREATE <positive capacity> [window] [interval]\n";
                    continue;
                }

                if (input >> winText) {
                    if (!readPositiveInt(winText, win)) {
                        cout << "Window must be a positive integer.\n";
                        continue;
                    }
                }

                if (input >> intervalText) {
                    if (!readPositiveInt(intervalText, interval)) {
                        cout << "Interval must be a positive integer.\n";
                        continue;
                    }
                }

                if (input >> extra) {
                    cout << "Too many arguments. Use: CREATE <capacity> [window] [interval]\n";
                    continue;
                }

                capacity = cap;
                windowSize = win;
                evaluationInterval = interval;

                engine.reset(
                    new AdaptiveEng(capacity, windowSize, evaluationInterval)
                );

                cout << "Cache created. Capacity = " << capacity << '\n';
            }

            else if (command == "PUT") {
                string key, value;

                if (!(input >> key >> value)) {
                    cout << "Usage: PUT <key> <value>\n";
                    continue;
                }

                cout << (
                    engine->put(key, value)
                    ? "PUT successful\n"
                    : "PUT failed (cache full and no victim available)\n"
                );
            }

            else if (command == "GET") {
                string key, value;

                if (!(input >> key)) {
                    cout << "Usage: GET <key>\n";
                    continue;
                }

                if (engine->get(key, value))
                    cout << key << " = " << value << '\n';
                else
                    cout << key << " not found\n";
            }

            else if (command == "REMOVE") {
                string key;

                if (!(input >> key)) {
                    cout << "Usage: REMOVE <key>\n";
                    continue;
                }

                cout << (
                    engine->remove(key)
                    ? "Removed\n"
                    : "Key not found\n"
                );
            }

            else if (command == "DISPLAY") {
                engine->display();
            }

            else if (command == "STATS") {
                printStats("CACHE", *engine);
            }

           else if (command == "MODE") {
                string mode;
                string extra;

                if (!(input >> mode)) {
                    cout << "Usage: MODE <FIFO|LRU|ADAPTIVE>\n";
                    continue;
                }

                for (char& c : mode)
                    c = static_cast<char>(
                        toupper(static_cast<unsigned char>(c))
                    );

                if (input >> extra) {
                    cout << "Too many arguments. Use: MODE <FIFO|LRU|ADAPTIVE>\n";
                    continue;
                }

                if (mode == "FIFO") {
                    engine->setManualPolicy(ReplacementType::FIFO);
                }
                else if (mode == "LRU") {
                    engine->setManualPolicy(ReplacementType::LRU);
                }
                else if (mode == "ADAPTIVE" || mode == "AUTO") {
                    engine->setAdaptiveMode();
                }
                else {
                    cout << "Usage: MODE <FIFO|LRU|ADAPTIVE>\n";
                    continue;
                }

                cout << "Mode set to "
                    << (engine->isAdaptiveMode()
                        ? "ADAPTIVE"
                        : policyName(engine->getCurrentPolicy()))
                    << '\n';
            }

            else if (command == "CLEAR") {
                engine->clear();
                cout << "Cache and statistics cleared.\n";
            }

            else if (command == "SEED") {
                string seedText;
                string extra;
                int seedValue;

                if (!(input >> seedText) ||
                    !readPositiveInt(seedText, seedValue)) {
                    cout << "Usage: SEED <positive integer>\n";
                    continue;
                }

                if (input >> extra) {
                    cout << "Too many arguments. Use: SEED <number>\n";
                    continue;
                }

                currentSeed = static_cast<unsigned int>(seedValue);

                srand(currentSeed);

                cout << "Random seed = " << currentSeed << '\n';
            }

            else if (command == "REPLAY" || command == "COMPARE") {
                string type;
                string countText;
                string extra;
                int count = 120;

                if (!(input >> type)) {
                    cout << "Usage: " << command
                        << " <REPEATED|SCAN|CHANGING|RANDOM> [count]\n";
                    continue;
                }

                if (input >> countText) {
                    if (!readPositiveInt(countText, count)) {
                        cout << "Request count must be a positive integer.\n";
                        continue;
                    }
                }

                if (input >> extra) {
                    cout << "Too many arguments. Use HELP for command syntax.\n";
                    continue;
                }

                for (char& c : type)
                    c = static_cast<char>(
                        toupper(static_cast<unsigned char>(c))
                    );
                if (count <= 0) {
                    cout << "Request count must be positive.\n";
                    continue;
                }

                vector<string> requests = makeRequests(type, count, capacity);

                if (requests.empty()) {
                    cout << "Unknown workload or invalid parameters. Use HELP.\n";
                    continue;
                }

                if (command == "REPLAY") {
                    Workload::run(requests, *engine);

                    cout << "Replayed " << requests.size() << " requests.\n";
                    printStats("CURRENT", *engine);
                }

                else {
                    AdaptiveEng fifoEngine(
                        capacity, windowSize, evaluationInterval
                    );

                    AdaptiveEng lruEngine(
                        capacity, windowSize, evaluationInterval
                    );

                    AdaptiveEng adaptiveEngine(
                        capacity, windowSize, evaluationInterval
                    );

                    fifoEngine.setManualPolicy(ReplacementType::FIFO);
                    lruEngine.setManualPolicy(ReplacementType::LRU);

                    preload(fifoEngine, capacity);
                    preload(lruEngine, capacity);
                    preload(adaptiveEngine, capacity);

                    Workload::run(requests, fifoEngine);
                    Workload::run(requests, lruEngine);
                    Workload::run(requests, adaptiveEngine);

                    cout << "Fair comparison on "
                         << requests.size()
                         << " identical GET requests:\n";

                    printStats("FIFO", fifoEngine);
                    printStats("LRU", lruEngine);
                    printStats("ADAPTIVE", adaptiveEngine);
                }
            }

            else {
                cout << "Unknown command. Type HELP.\n";
            }
        }

        catch (const exception& e) {
            cout << "Error: " << e.what() << '\n';
        }
    }

    cout << "Goodbye.\n";
    return 0;
}
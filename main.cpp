
#include "Cache.h"
using namespace std;

int main() {
    Cache cache(3);

    string value;

    cout << "PUT TEST\n";
    cout << cache.put("A", "100") << endl;
    cout << cache.put("B", "200") << endl;
    cout << cache.put("C", "300") << endl;

    cache.display();

    cout << "\nGET TEST\n";
    if (cache.get("A", value))
        cout << "A = " << value << endl;
    if (!cache.get("D", value))
        cout << "D not found\n";

    cout << "\nUPDATE TEST\n";
    cache.put("A", "500");
    if (cache.get("A", value))
        cout << "A = " << value << endl;

    cout << "\nCAPACITY TEST\n";
    cout << cache.put("D", "400") << endl;

    cout << "\nREMOVE TEST\n";
    cout << cache.remove("B") << endl;

    cache.display();

    cout << "\nINSERT AFTER REMOVE\n";
    cout << cache.put("D", "400") << endl;

    cache.display();

    cout << "\nCLEAR TEST\n";
    cache.clear();
    cache.display();

    return 0;
}

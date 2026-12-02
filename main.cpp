#include <iostream>
#include "Cache.h"
using namespace std;

int main() {

    Cache c(3);

    c.insert(10, 100);
    c.insert(20, 200);
    c.insert(30, 300);

    cout << "First state:\n";
    c.display();

    c.insert(40, 400);

    cout << "\nAfter inserting 40:\n";
    c.display();

    return 0;
}
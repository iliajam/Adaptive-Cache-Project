#include <iostream>
#include "Cache.h"

using namespace std;

int main() {

    Cache c(3);
    c.insert(10, 100);
    c.insert(20, 200);
    c.insert(30, 300);
    c.insert(40, 400);

    c.display();

    
}
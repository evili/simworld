#include <iostream>
#include "version.h"

World theWorld = World(); // Create a global instance of World 

int main() {
    std::cout << "Hello from world " << WORLD_VERSION << "\n";
    return 0;
}

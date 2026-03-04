#include "spdlog/spdlog.h"
#include "spdlog/sinks/stdout_color_sinks.h"
#include "version.h"
#include "World.h"

auto mainLogger = spdlog::stdout_color_mt("main");

World theWorld = World(); // Create a global instance of World 

int main() {
    int steps = 1000; // Number of steps to advance the world
    mainLogger->info("Initializing world v{}", WORLD_VERSION);
    theWorld.init(); // Initialize the world with the first Moss
    mainLogger->info("Advancing {} steps...", steps);
    int done = theWorld.advance(steps);
    mainLogger->info("World simulation completed after {} steps.", done);
    int aliveCount = theWorld.getAliveCount(); // Get the count of alive things without advancing
    mainLogger->info("Alive things: {}", aliveCount);
    return 0;
}

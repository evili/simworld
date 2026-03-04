#include <memory>
#include <stdexcept>
#include "spdlog/spdlog.h"
#include "spdlog/sinks/stdout_color_sinks.h"

#include "World.h"
#include "Thing.h"
#include "Moss.h"

std::random_device rd; 
std::mt19937 worldRandomGenerator;
std::uniform_real_distribution<double> unirand(0.0, 1.0);

auto logger = spdlog::stdout_color_mt("World");

World::World()
    : energy(DEFAULT_ENERGY), entropy(DEFAULT_ENTROPY), mutationRate(DEFAULT_MUTATION_RATE) {
    // Default constructor initializes properties with default values
}

World::World(double energy, double entropy, double mutationRate)
    : energy(energy), entropy(entropy), mutationRate(mutationRate) {
    // Validate energy is positive
    if (this->energy <= 0.0) {
        throw std::invalid_argument("Energy must be positive");
    }
    
    // Validate entropy is positive
    if (this->entropy <= 0.0) {
        throw std::invalid_argument("Entropy must be positive");
    }
    
    // Validate mutationRate is between 0.0 and 1.0
    if (this->mutationRate < 0.0 || this->mutationRate > 1.0) {
        throw std::invalid_argument("Mutation rate must be between 0.0 and 1.0");
    }
}

double World::getEnergy(Thing* thing) {

    auto it = grid.find({thing->x, thing->y});
    if (it == grid.end() || it->second.empty()) {
        return 0.0; // No things at this position, so no energy
    }
    // Return energy divided by number of things at that position
    double local_energy = energy / it->second.size();
    // Decrease energy based on distance from origin (0,0)
    // At (0,0) it should be energy decaying with distance.
    // moderated by entropy (higher entropy decays faster).
    local_energy /= (abs(thing->x) + abs(thing->y) + 1.0) / (1.0 - entropy);

    return local_energy;
}

void World::bornToAlive() {
        
        logger->info("Moving born things to aliveThings...");
        for (auto born = bornThings.begin(); born != bornThings.end(); ++born) {
            aliveThings.push_back(std::move(*born)); // Move to aliveThings
            // Keep grid updated with new alive thing's position
            // grid[{(*born)->x, (*born)->y}].push_back(born);
            born = aliveThings.erase(born); // Remove from bornThings
    }
}

void World::aliveToDead() {
    logger->info("Moving dead things to deadThings...");
    for(auto dead = aliveThings.begin(); dead != aliveThings.end(); ++dead) {
        if ((*dead)->isAlive()) {
            continue; // Move to next if still alive
        } else {    
            // Move to deadThings
            deadThings.push_back(std::move(*dead));
            //grid[{(*dead)->x, (*dead)->y}].push_back(dead);
            dead = aliveThings.erase(dead); // Remove from aliveThings
        }
    }
}

int World::advance(int steps) {
    int step = 0;
    logger->info("Advancing world simulation for {} steps...", steps);
    for(step = 0; step < steps; step++) {
        // First, move any dead things from aliveThings to deadThings
        aliveToDead();
        // Then, move newly born things into the alive collection
        bornToAlive();
        // Call cycle() on each alive thing (only if there is at least one)
        if (!aliveThings.empty()) {
            for (auto& thing : aliveThings) {
                thing->cycle();
            }
        }
        else {
            logger->info("No alive things to cycle.");
            break; // Exit the loop if there are no alive things to cycle
        }
    }
    return step;
}

double World::getEntropy() const {
    return entropy;
}

void World::addThing(Thing* thing) {
    logger->info("Adding a new thing to the world...");
    if (thing) {
        thing->setWorld(this);
    }
    bornThings.push_back(std::unique_ptr<Thing>(thing));
}

void World::init() {
    logger->info("Initializing world with default moss...");
    Moss* first = new Moss(this);
    first->alive = true;
    // setWorld will be called inside addThing
    addThing(first);
}

// Get count of all alive things in the world
size_t World::getAliveCount() const {
        return aliveThings.size();
}

// Get count of alive things at a specific position
size_t World::getAliveCountAt(int x, int y) {
    auto it = grid.find({x, y});
    if (it == grid.end()) {
        return 0; // No things at this position
    }
    return (it != grid.end()) ? it->second.size() : 0;
}

#include "World.h"
#include "Thing.h"
#include "Moss.h"
#include <memory>
#include <stdexcept>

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
    if (bornThings.empty()) {
        return energy;  // No things, return full world energy
    }
    return energy / bornThings.size();
}

void World::advance(int steps) {
    int step = 0;
    for(step = 0; step < steps; step++) {
    // First, move any dead things from aliveThings to deadThings
    for (auto it = aliveThings.begin(); it != aliveThings.end(); ) {
        if (!(*it)->isAlive()) {
            deadThings.push_back(std::move(*it));
            it = aliveThings.erase(it);
        } else {
            ++it;
        }
    }

    // Then, move newly born things into the alive collection
    for (auto &b : bornThings) {
        if (b) b->setWorld(this);
        aliveThings.push_back(std::move(b));
    }
    bornThings.clear();
    
    // Call cycle() on each alive thing (only if there is at least one)
    if (!aliveThings.empty()) {
        for (auto &a : aliveThings) {
            if (a) a->cycle();
        }
    }
    else {
        cout << "No alive things to cycle." << endl;
    }
    }
    return step;
}


double World::getEntropy() const {
    return entropy;
}

void World::addThing(std::unique_ptr<Thing> thing) {
    if (thing) {
        thing->setWorld(this);
    }
    bornThings.push_back(std::move(thing));
}

void World::init() {
    auto m = std::make_unique<Moss>();
    // setWorld will be called inside addThing
    addThing(std::move(m));
}

#ifndef WORLD_H
#define WORLD_H

#include <vector>
#include <memory>

// Forward declaration
class Thing;

const double DEFAULT_ENERGY = 2.0;
const double DEFAULT_ENTROPY = 1.0/128.0;
const double DEFAULT_MUTATION_RATE = 1.0/1024.0;

class World {
public:
    // Default constructor
    World();
    
    // Constructor with parameters
    World(double energy, double entropy, double mutationRate);
    
    // Initialize world with default organisms
    void init();
    
    // Advance the world simulation and move dead things to deadThings
    void advance(int steps = 100);
    
    // Get energy divided by number of things
    double getEnergy(Thing* thing);
    
    // Get world entropy
    double getEntropy() const;
    
    // Add a thing to the world
    void addThing(std::unique_ptr<Thing> thing);

private:
    double energy;
    double entropy;
    double mutationRate;
    std::vector<std::unique_ptr<Thing>> aliveThings;
    std::vector<std::unique_ptr<Thing>> bornThings;
    std::vector<std::unique_ptr<Thing>> deadThings;
};

#endif // WORLD_H

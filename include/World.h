#pragma once

#include <vector>
#include <map>
#include <memory>
#include <random>
#include <unordered_map>

#include "Position.h"
#include "Thing.h"

const double DEFAULT_ENERGY = 2.0;
const double DEFAULT_ENTROPY = 1.0/128.0;
const double DEFAULT_MUTATION_RATE = 1.0/1024.0;

extern std::random_device rd; 
extern std::mt19937 worldRandomGenerator;
extern std::uniform_real_distribution<double> unirand;

class World {
public:
    // Default constructor
    World();
    
    // Constructor with parameters
    World(double energy, double entropy, double mutationRate);
    
    // Initialize world with default organisms
    void init();
    
    // Advance the world simulation and move dead things to deadThings
    int advance(int steps = 100);
    
    // Get energy divided by number of things
    double getEnergy(Thing* thing);
    
    // Get world entropy
    double getEntropy() const;
    
    // Add a thing to the world at position (x, y)
    void addThing(Thing *thing);
    // Get mutation
    bool getMutation() const {
        return (unirand(worldRandomGenerator) >= mutationRate);
    };
    // Get count of alive things
    size_t getAliveCount() const;

    // Get count of alive things at a specific position
    size_t getAliveCountAt(int x, int y);

private:
    double energy;
    double entropy;
    double mutationRate;
    std::vector<std::unique_ptr<Thing>> aliveThings;
    std::vector<std::unique_ptr<Thing>> bornThings;
    std::vector<std::unique_ptr<Thing>> deadThings;

    std::unordered_map<Position, std::vector<Thing*>, PosHash> grid;
    void bornToAlive();
    void aliveToDead();
};

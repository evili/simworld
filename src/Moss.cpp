#include "Moss.h"
#include <memory>

std::random_device rd; 
std::mt19937 gen(rd()); 
std::normal_distribution<double> mutationFactor(1.0, 0.0009765625);

Moss::Moss(Moss &parent) {
    energy = parent.energy;
    minEnergySon = parent.minEnergySon;
    energySon = parent.energySon;
    alive = parent.alive;
    world = parent.world;
}

void Moss::move() {
    // Moss doesn't move.
}

void Moss::eat() {
    if (world != nullptr) {
        energy += world->getEnergy(this);
    }
}

void Moss::son() {
    if (world != nullptr && energy >= minEnergySon) {
        // Calculate newborn energy
        double newbornEnergy = energy * energySon * (1.0 - world->getEntropy());
        
        // Create new Moss offspring
        auto offspring = std::make_unique<Moss>(*this);
        offspring->energy = newbornEnergy;
        offspring->world = world;
        
        // Parent loses energy in reproduction
        energy -= energy * energySon;

        offspring->mutate(); // Apply mutation to offspring
        
        // Add offspring to world
        world->addThing(std::move(offspring));
    }
}

Moss::mutate() {
    double r = std::rand();
    if (r <= world->getMutation()) {
        r = std::rand();
        double factor = mutationFactor(gen);
        energySon *= factor;
    }
    
}

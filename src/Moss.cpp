#include <memory>
#include <random>

#include "Moss.h"
#include "World.h"

std::normal_distribution<double> mutationFactor(1.0, 0.0009765625);

Moss::Moss(Moss &parent) {
    energy = parent.energy;
    minEnergySon = parent.minEnergySon;
    energySon = parent.energySon;
    alive = parent.alive;
    world = parent.world;
    x = parent.x;
    y = parent.y;
}

void Moss::move() {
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
        Moss* offspring = new Moss(*this); // Copy current Moss to offspring
        offspring->energy = newbornEnergy;
        
        // Parent loses energy in reproduction
        energy -= (energy * energySon);

        offspring->mutate(); // Apply mutation to offspring

        // Spread offspring around parent position
        double spread = (unirand(worldRandomGenerator) * offspring->energySon * (1.0 - world->getEntropy()))/2.0;
        double angle = unirand(worldRandomGenerator) * 2.0 * M_PI; // Random angle for spread
        offspring->x += (int) (spread * cos(angle));
        offspring->y += (int) (spread * sin(angle));
        offspring->energy -= spread; // Energy cost of spreading

        // Add offspring to world at origin
        world->addThing(offspring);
    }
}

void Moss::mutate() {
    double factor;
    if (world->getMutation()) {
        factor = mutationFactor(worldRandomGenerator);
        energySon *= factor;
    }

    if (world->getMutation()) {
        factor = mutationFactor(worldRandomGenerator);
        minEnergySon *= factor;
    }
}

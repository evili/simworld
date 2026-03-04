#include "Thing.h"

Thing::Thing(World* world) :
        energy(THING_DEFAULT_ENERGY),
        minEnergySon(THING_DEFAULT_MIN_ENERGY_SON),
        energySon(THING_DEFAULT_ENERGY_SON),
        x(0),
        y(0),
        alive(true),
        world(world) {
        }

Thing::Thing(double energy, double minEnergySon, double energySon, int x, int y, World* world) :
        energy(energy),
        minEnergySon(minEnergySon),
        energySon(energySon),
        x(x),
        y(y),
        alive(true),
        world(world) {
        if (this->energy <= 0.0) {
            throw std::invalid_argument("energy must be greater than 0");
        }
        if (this->minEnergySon <= 0.0) {
            throw std::invalid_argument("minEnergySon must be greater than 0");
        }
        if (this->energySon <= 0.0) {
            throw std::invalid_argument("energySon must be greater than 0");
        }
        if (this->energySon > 1.0) {
            throw std::invalid_argument("energySon must be greater than 0");
        }

    }

virtual void Thing::die() final {
    if (energy <= 0.0) alive = false;
}

virtual void Thing::cycle() final {
    if (!alive) return; // Dead things don't do anything
        energy -= 1.0; // Energy cost of living
        move();
        eat();
        son();
        die();
}
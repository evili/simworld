#ifndef THING_H
#define THING_H

#include <stdexcept>

// Forward declaration
class World;

class Thing {
public:
    // Default constructor with safe defaults
    Thing(World* world = nullptr)
        : energy(1.0), minEnergySon(1.0), energySon(1.0), alive(true), world(world) {
    }

    // Constructor that validates inputs (> 0)
    Thing(double energy, double minEnergySon, double energySon, World* world = nullptr)
        : energy(energy), minEnergySon(minEnergySon), energySon(energySon), alive(true), world(world) {
        if (this->energy <= 0.0) {
            throw std::invalid_argument("energy must be greater than 0");
        }
        if (this->minEnergySon <= 0.0) {
            throw std::invalid_argument("minEnergySon must be greater than 0");
        }
        if (this->energySon <= 0.0) {
            throw std::invalid_argument("energySon must be greater than 0");
        }
    }

    virtual ~Thing() = default;

    // Associate this Thing with a World
    void setWorld(class World* w) { world = w; }

    // Query if the thing is alive
    bool isAlive() const { return alive; }

    // Pure virtual (abstract) lifecycle methods
    virtual void move() = 0;
    virtual void eat() = 0;
    virtual void son() = 0;
    virtual void mutate() = 0;
    virtual void die() final {
        if (energy <= 0.0) alive = false;
    }

    // Non-overridable cycle: calls the lifecycle steps in order
    virtual void cycle() final {
        if (!alive) return; // Dead things don't do anything
        move();
        eat();
        son();
        die();
    }

protected:
    double energy;
    double minEnergySon;
    double energySon;
    bool alive;
    World* world;
};

#endif // THING_H

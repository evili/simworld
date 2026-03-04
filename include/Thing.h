#pragma once

#include <stdexcept>

// Forward declaration
class World;

const double THING_DEFAULT_ENERGY = 5.0;
const double THING_DEFAULT_MIN_ENERGY_SON = 5.0;
const double THING_DEFAULT_ENERGY_SON = 0.125;


class Thing {
public:
    friend class World; // Allow World to access private members of Thing

    // Default constructor with safe defaults
    Thing(World* world = nullptr);

    // Constructor that validates inputs (> 0)
    Thing(double energy, double minEnergySon, double energySon, int x, int y, World* world = nullptr);

    // Associate this Thing with a World
    void setWorld(class World* w) { world = w; }

    // Query if the thing is alive
    bool isAlive() const { return alive; }

    // Pure virtual (abstract) lifecycle methods
    virtual void move() = 0;
    virtual void eat() = 0;
    virtual void son() = 0;
    virtual void mutate() = 0;
    virtual void die() final;
    virtual void cycle() final;

protected:
    int x, y;
    double energy;
    double minEnergySon;
    double energySon;
    bool alive;
    World* world;
};

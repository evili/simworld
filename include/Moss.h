#pragma once

#include "Thing.h"

class Moss : public Thing {
public:
    Moss(World *world = nullptr) : Thing(world) {};
    Moss(Moss &parent);

    void move() override;
    void eat() override;
    void son() override;
    void mutate() override;
};
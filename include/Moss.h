#ifndef MOSS_H
#define MOSS_H

#include "Thing.h"

class Moss : public Thing {
public:
    Moss() = default;
    ~Moss() override = default;
    Moss(Moss &parent);

    void move() override;
    void eat() override;
    void son() override;
    void mutate() override;
};

#endif // MOSS_H

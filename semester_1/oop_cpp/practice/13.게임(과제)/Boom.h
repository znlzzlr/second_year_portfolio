#ifndef Boom_H
#define Boom_H
#include <cstdlib>
#include "GameObject.h"


class Boom : public GameObject {
public:
    Boom(int x, int y, int distance);
    virtual ~Boom();

    virtual void move();
    virtual char getShape();

    bool Bang();

};

#endif
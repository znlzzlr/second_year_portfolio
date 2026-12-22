#ifndef Food_H
#define Food_H
#include <cstdlib>
#include "GameObject.h"


class Food : public GameObject {
public:
    Food(int x, int y, int distance);
    virtual ~Food();

    virtual void move();
    virtual char getShape();
};

#endif
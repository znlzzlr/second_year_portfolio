#ifndef Human_H
#define Human_H
#include <cstdlib>
#include "GameObject.h"

class Human : public GameObject {
public:
    Human(int x, int y, int distance);
    virtual ~Human();

    virtual void move();
    virtual char getShape();
};

#endif
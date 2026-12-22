#ifndef MONSTER_H
#define MONSTER_H
#include <cstdlib>
#include "GameObject.h"

class Monster : public GameObject {
public:
    Monster(int x, int y, int distance);
    
    virtual ~Monster();


    virtual void move();
    virtual char getShape();
};
#endif
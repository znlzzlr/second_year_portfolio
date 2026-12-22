#include <string>
#include <cstdlib>
#include <iostream>
#include <ctime>
#include "Boom.h"


using namespace std;


Boom::Boom(int x, int y, int distance) : GameObject(x, y, distance) {}
Boom::~Boom() {

}


void Boom::move() {
    if (distance > 0) {
        distance--;
    }
}


bool Boom::Bang() {
    if (distance == 0) return true;
    return false;
}

char Boom::getShape() { 
    if (this->distance == 3) return '3'; 
    if (this->distance == 2) return '2';
    if (this->distance == 1) return '1';
    return '0';
}

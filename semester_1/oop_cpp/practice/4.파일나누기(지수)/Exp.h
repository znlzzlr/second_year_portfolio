#ifndef EXP_H
#define EXP_H
#include <iostream>
#include <thread>
#include <chrono>
using namespace std;

class Exp {
    int base;
    int exp;

public:
    Exp(int b, int e);
    Exp(int b);
    Exp();

    int getBase();
    int getExp();
    int getValue();
    bool equals(Exp b); //true랑 false를 반환함
};
#endif
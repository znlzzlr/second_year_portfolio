#ifndef Game_H
#define Game_H
#include <cstdlib>
#include "GameObject.h"


class Game {
    char map[MAXX][MAXY]; // 맵
    GameObject* m[5]; // 휴, 몬, 푸 저장할 공간인가
    int state; // 0:게임중, 1:몬스터 승, 2:휴먼 승 // 어라 이거 안 썼다
public:
    Game();
    ~Game();
    void run();
    void update();
    void clear();
    void draw();
};


#endif
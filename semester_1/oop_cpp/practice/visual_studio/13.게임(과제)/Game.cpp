#include <string>
#include <cstdlib>
#include <iostream>

#include "Game.h"
#include "Gameobject.h"
#include "Human.h"
#include "Monster.h"
#include "Food.h"
#include "Boom.h"

using namespace std;

/*
    char map[20][10]; // 맵
    GameObject* m[3]; // 휴, 몬, 푸 저장할 공간인가
    int state; // 0:게임중, 1:몬스터 승, 2:휴먼 승
public:
    Game() {};
    ~Game() {}
    void run();
    void update();
    void clear();
    void draw();
};
*/

Game::Game() {

    m[0] = new Human(0, 0, 3);
    m[1] = new Monster(19, 9, 2);
    m[2] = new Food(9, 5, 1);

    int boomx = rand() % 20;
    int boomy = rand() % 10;
    m[3] = new Boom(boomx, boomy, 3);

    run();
}

Game::~Game() {
    printf("**게임을 종료합니다**\n");
}

void Game::run() {
    char i;
    
    printf("**게임을 시작합니다**\n");

    while (!(m[0]->collide(m[1]))) {
        system("cls");
        draw();

        if (m[0]->collide(m[2])) {
            clear();
            break;
        }


        m[0]->move();
        m[1]->move();
        m[2]->move();



        m[3]->move();



        Boom* bomb = (Boom*)m[3];

        if (bomb->Bang()) {
            int boomx = bomb->getx();
            int boomy = bomb->gety();

            int hx = m[0]->getx();
            int hy = m[0]->gety();
            bool horizon = (abs(hy - boomy) <= 1);

            bool vertical = (abs(hx - boomx) <= 1);

            if (horizon || vertical) {
                break;
            }
        }

        if (m[3]->getShape() == '0') {
            m[3] = new Boom(rand() % 20, rand() % 10, 3);
        }


    }

    if ((m[0]->collide(m[1]))) {
        system("cls");
        printf("게임오버\n");
    }
}

void Game::update() {

}

void Game::clear() { // 화면 클리어가 아니라 게임 클리어였냐
    system("cls");
    printf("게임 클리어\n");
    
    
}

void Game::draw() {

    



    int humanx = m[0]->getx();
    int monsterx = m[1]->getx();
    int foodx = m[2]->getx();
    int humany = m[0]->gety();
    int monstery = m[1]->gety();
    int foody = m[2]->gety();

    int boomx = m[3]->getx();
    int boomy = m[3]->gety();

    for (int i = 0; i <= MAXY; i++) {
        for (int j = 0; j <= MAXX; j++) {
            
            if (j == humanx && i == humany) {
                printf("H");
            }
            else if (j == monsterx && i == monstery) {
                printf("M");
            }
            else if (j == foodx && i == foody) {
                printf("@");
            }
            else if (j == boomx && i == boomy) {
                printf("%c", m[3]->getShape());
            }
            else if (m[3]->getShape() != 'X' && (
                (abs(i - boomy) <= 1) ||
                (abs(j - boomx) <= 1)   
                )) {
                printf("*");
            }
            else
                printf("-");
        }
        printf("\n");
    }

}


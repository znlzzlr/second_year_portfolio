#include <string>
#include <cstdlib>

#include "GameObject.h"

using namespace std;


GameObject::GameObject(int startX, int startY, int distance) {
    x = startX;
    y = startY;
    this->distance = distance;
}

GameObject::~GameObject() {} // 기본 클래스 소멸자 딱히 하는거 없으니까 가상으로

// 순수 가상 함수 2개 >> 하위 클래스의 기술을 강제함

int GameObject::getx() { return x; }
int GameObject::gety() { return y; }

bool GameObject::collide(GameObject* p) { // this(호출하는 휴먼)과 파라미터로 받은 객체 (몬스터 or 푸드)의 충돌 검사
    if (this->x == p->getx() && this->y == p->gety()) {
        return true;
    }
    else {
        return false;
    }
}

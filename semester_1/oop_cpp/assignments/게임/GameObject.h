#ifndef GAMEOBJECT_H
#define GAMEOBJECT_H

#define MAXX 19
#define MAXY 9


class GameObject { // 기본 클래스 (게임 물체에 대한 정보를 명시)
protected: 
    int distance; // 자식클래스에게 접근 허용
    int x, y; // 한번에 이동하는 거리
public:
    GameObject(int startX, int startY, int distance);

    virtual ~GameObject();

    virtual void move() = 0;
    virtual char getShape() = 0;
        // 순수 가상 함수 2개 >> 하위 클래스의 기술을 강제함

    int getx();
    int gety();

    bool collide(GameObject* p);  // this(호출하는 휴먼)과 파라미터로 받은 객체 (몬스터 or 푸드)의 충돌 검사
};

#endif 
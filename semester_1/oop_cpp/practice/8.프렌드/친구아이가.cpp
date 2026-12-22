#include <iostream>
#include <cstdio>
using namespace std;

class Rect;
bool equals(Rect r, Rect s);
// 전방참조 (Rect클래스가 선언되기 전에 먼저 이퀄스에서 먼저 참조되는 것을 방지하기 위해 함수를 선언해둔다)

class Rect2 {
public:
    bool equals2(Rect r, Rect s); // Rect를 인자로 받으므로 Rect가 더 위에 선언되어있어야 하며
}; // Rect2::equals2를 프렌드로 등록하려면 이 클래스의 명세가 Rect보다 먼저 나와야 함

class Rect {
    int width, height;
public:
    Rect(int width, int height) {
        this->width = width; this->height = height;
    }

    friend bool equals(Rect r, Rect s); // 외부 함수를 프렌드로 선언하여 위드, 헤이트의 접근을 허용함
    friend bool Rect2::equals2(Rect r, Rect s); // 다른 클래스의 멤버함수를 프렌드로 꺼내옴
};



bool equals(Rect r, Rect s) { // 외부의 전역변수. width와 height에 접근할 수 있는 이유가 프렌드로 선언되어있기 때문
    if (r.width == s.width && r.height == s.height)
        return true;
    else
        return false;
}

int main() {


    return 0;
}
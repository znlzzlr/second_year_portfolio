#include <cstdlib>
#include "Human.h"
#include <iostream>


using namespace std;
Human::Human(int x, int y, int distance) : GameObject(x, y, distance) { // 부모에게 위임생성 (상속 관계에서는 부모 생성자의 생성자가 먼저 호출되므로)

}
Human::~Human() {}

void Human::move() {
    cout << "위(w), 왼쪽(a), 아래(s), 오른쪽(d)>>  ";
    char c;
    cin >> c;

    switch (c) {
    case 'w':
        y--;
        if (y < 0) y = 0;
        break;
    case 'a':
        x--;
        if (x < 0) x = 0;
        break;
    case 's':
        y++;
        if (y >= MAXY) y = MAXY;
        break;
    case 'd':
        x++;
        if (x >= MAXX) x = MAXX;
        break;
    }
}
char Human::getShape() { return 'H'; }
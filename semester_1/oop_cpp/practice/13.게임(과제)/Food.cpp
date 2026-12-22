#include <cstdlib>
#include <ctime>
#include "Food.h"


using namespace std;

Food::Food(int x, int y, int distance) : GameObject(x, y, distance) {} // 부모에게 위임생성 (상속 관계에서는 부모 생성자의 생성자가 먼저 호출되므로)
Food::~Food() {}



void Food::move() { // 60%확률로 이동 x
    int n;
    // x이동
    n = rand() % 5;
    if (n == 0) x += distance;
    else if (n == 1) x -= distance;

    if (x < 0) x = 0;
    if (x >= MAXX) x = MAXX;

    // y이동
    n = rand() % 5;
    if (n == 0) y += distance;
    else if (n == 1) y -= distance;

    if (y < 0) y = 0;
    if (y >= MAXY) y = MAXY;
}
char Food::getShape() { return '@'; }

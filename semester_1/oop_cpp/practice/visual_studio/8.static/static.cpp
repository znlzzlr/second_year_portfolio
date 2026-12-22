#include <iostream>
#include <cstdio>
using namespace std;

class Circle {
    int radius;
    static int numOfCircles; // 클래스의 정적 멤버 선언
public:
    Circle(int radius = 1) {
        this->radius = radius;
        numOfCircles++;
    }
    ~Circle() {
        numOfCircles--;
    }
    int getRadius() {
        return radius;
    }

    static int getNumOfCircles() { // 스태틱 변수는 컴파일 시 부터 존재하니 이에 접근하는 함수 또한 컴파일 시 부터 사용 가능해야 함
        return numOfCircles;
    }


};

// static변수 초기화
int Circle::numOfCircles = 0;

int main() {

    // 객체 생성 전
    cout << "생성된 원의 개수:" << Circle::getNumOfCircles() << endl;
    // 객체가 생성되기 전에도 호출할 수 있어야 하므로 클래스이름::함수 의 형식을 가진다

    Circle* p = new Circle[10]; // 10
    Circle* q = new Circle; // 11
    Circle pizza; // 12 (프로그램(메인함수)종료 시 소멸하는 객체

    cout << "생성된 원의 개수:" << pizza.getNumOfCircles() << endl;
    // 객체가 생성된 이후에는 객체 이름으로도 접근이 가능하다 (모든 서클 객체들이 공유)

    delete[] p; // -10
    cout << "남은 원의 개수:" << Circle::getNumOfCircles() << endl;

    delete q; // -1
    cout << "남은 원의 개수:" << Circle::getNumOfCircles() << endl;

    return 0;
}v
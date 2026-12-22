#include <iostream>
using namespace std;
class Circle {
private:
    // 반지름 변수
    int radius;

public:
    // 넓이 리턴
    double getArea();

    // 반지름 설정
    void setRadius(int input);
    // 반지름 접근
    int getRadius();

    // 생성자
    Circle();
    Circle(int radius);
    // 소멸자
    ~Circle();
};

// 넓이 리턴
double Circle::getArea() {
    return 3.14 * radius * radius;
}

// 반지름 설정
void Circle::setRadius(int input) {
    this -> radius = input;
}
// 반지름 접근
int Circle::getRadius() {
    return radius;
}

// 생성자 
// 그런데 this 포인터를 명시한!
Circle::Circle() {
    this->radius = 1;
}
// 이러한 상황의 가독성을 위해 this 포인터를 사용하곤 함
Circle::Circle(int radius) {
    this -> radius = radius; 
}

// 소멸자
Circle::~Circle() {
    //cout << "반지름이 "  << radius << "인 객체의 소멸자를 작동시킵니다\n"; 
    return;
}




//////////////////////////////////////////////////////// 메인 ////////////////////////////////////////////////////////
int main() {



    return 0;
}
// this 포인터
// 객체 자신을 가르키는 포인터
// 클래스의 멤버 함수 내에서만 사용
// 개발자가 선언하는 변수가 아니라 컴파일러가 선언한 변수임 (객체 자신의 주소가 필요하였을 때 컴파일러가 제공)
// 즉 컴파일러에 의해 멤버함수에 묵시적으로 삽입 선언되는 매개변수 (기본생성자, 기본소멸자랑 비슷한 느낌)
// 
#include <iostream>
using namespace std;

// 클래스 설계 = 클래스 정의
// 캡슐화 > 강력한 보호의 기능 > 함부로 수정하거나 건드릴 수 없음 > 그 중 특히 데이터를 보호하려는 용도
class Circle {
private: // 해당 클래스 내에서만 접근이 가능
    int radius; // 객체의 특성 >> 멤버변수

public: // 어디서든 접근이 가능
    double getArea() {  // 객체의 기능 >> 멤버함수(예: 면적을 구하가)(리턴타입, 함수이름, 파라미터정보가 필요)
        return 3.14 * radius * radius;
    }
    //radius 초기화, set기능 함수
    void setRadius(int input) {
        radius = input; // 각 객체들의 radius값을정할 수 있게
    }
    int getRadius() { // 각 객체에게 할당왼 radius값에 접근할 수 있게
        return radius;
    }

    // 생성자함수 > 멤버 변수의 초기화 등
    // 리턴형이 없고 / 클래스와 이름이 같으며 / 매개변수는 가능
    // 객체를 만들 떄(main에서 선언을 할 때) 자동으로 작동이 되기 때문에 반드시 public에 위치
    // 또한 생성자는 중복이 가능하다 (매개변수의 수와 타입이 달라야 함)(구별이 가능해야하기 때문에)
    // 생성자 함수를 구현하지 않은 경우, 기본생성자가( Circle(){} ) 삽입되어 실행됨(생성자함수가 하나도 없으면 안되기 때문에)
    
    Circle(); // 클래스 바깥에서 위임생성자를 통해 1을 넣을거임
    
    Circle(int r) {
        radius = r;
    }

    ~Circle(); // 소멸자 정의
};

Circle::Circle() :Circle(1) {} // Circ;e(int r)의 생성자를 호출
// Circle(1)은 위임생성자 
// Circle(1)로 호출되는 Circle(int r)은 타겟생성자이다

Circle::~Circle() {
    cout << "반지름이 "  << radius << "인 객체의 소멸자를 작동시킵니다\n"; 
    // 프로그램이 끝나기 직전 호출되어서 터미널에서 확인 가능
    // 선언과 역순으로 소멸(스택에 생성되기 때문에)
    return;
}

/*
일반적으로는 프로토타입처럼 함수 이름만 선언해두고(예: double getArea();) 코드의 내용은 외부에
double Circle::getArea() {
    return 3.14 * radius * radius;
}

Circle::Circle(){
    radius = 1;
}
해당 방식으로 작성한다
*/

int main() {
    // 객체 생성 - 즉 메모리 할당 - 선언
    Circle pizza; // circle클래스를 통해 pizza객체 선언

    //pizza.radius = 10; radius는 보호받고있기 때문에 이런식으로 변수접근이 불가능하다
    pizza.setRadius(10);
    cout << "피자의 면적은: " << pizza.getArea() << "입니다" << endl;
    cout << "피자의 반지름은: " << pizza.getRadius() << "입니다" << endl;


    Circle donut; //Circle donut(7) 로 선언하면 생성자 함수 중 int r을 매개변수로 받는 함수가 호출되어 radius가 7로 설정됨
    //    donut.setRadius(5); // 반지름이 기본으로 세팅된 1로 사용됨
    cout << "도넛의 면적은: " << donut.getArea() << "입니다" << endl;
    cout << "도넛의 반지름은: " << donut.getRadius() << "입니다" << endl;
    //return 0;
}
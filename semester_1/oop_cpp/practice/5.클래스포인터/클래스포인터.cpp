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
    Circle(int r);
    // 소멸자
    ~Circle();
};

// 넓이 리턴
double Circle::getArea() {
    return 3.14 * radius * radius;
}

// 반지름 설정
void Circle::setRadius(int input) {
    radius = input;
}
// 반지름 접근
int Circle::getRadius() {
    return radius;
}

// 생성자
Circle::Circle() :Circle(1) {} // 파라미터 없이 생성할 경우 반지름 1
Circle::Circle(int r) {
    radius = r;
}

// 소멸자
Circle::~Circle() {
    //cout << "반지름이 "  << radius << "인 객체의 소멸자를 작동시킵니다\n"; 
    return;
}

// 메인
int main() {
    /*
    Circle pizza;
    pizza.setRadius(10);

    Circle donut(3);

    // 객체 포인터
    Circle *p, *q; // 포인터 변수 선언
    p = &donut; // 도넛 객체의 주소값을 p변수에 저장

    cout << "도넛 면적: " << p -> getArea() << endl; // p가 가르키는 주소값에 있는 주소밸류를 호출
    cout << "도넛 면적: " << donut.getArea() << endl;
    cout << "도넛 면적: " << (*p).getArea() << endl; // 위 문장과 동일 (걍 c문법임 ㅇㅇ)

    q = &pizza;
    cout << "피자 면적: "<< q -> getArea() << endl;
    cout << "피자 면적: "<< pizza.getArea() << endl;
    cout << "피자 면적: "<< (*q).getArea() << endl;
    */

    // 객체 배열
    Circle circleArray[3];
    // 아무것도 입력해주지 않은 객채배열을 선언할 경우 해당 배열의 요소들은 기본 생성자를 통해 생성되어 저장된다
    Circle sample[3] = { Circle(10), Circle(5), Circle() };
    // 직접 생성자들을 호출하여 객체배열을 초기화하여 선언할 수 있다

    // 물론 객체배열 또한 다차원배열로 생성할 수 있음

    for (int i = 0; i < 3; i++) {
        cout << "배열 " << i << "번의 면적 = " << circleArray[i].getArea() << endl;
    }cout << endl;

    circleArray[0].setRadius(10);
    cout << "수정된 배열 " << "0" << "번의 면적 = " << circleArray[0].getArea() << endl;

    // 객체 배열과 포인터... 라고 해봤자 배열의 이름은 그 배열의 0번을 가르키는 포인터겠지 머
    circleArray->setRadius(5); // 이름을 통해 0번의 객체에 접근 및 수정
    cout << "포인터로 접근되어 수정된 배열 " << "0" << "번의 면적 = " << circleArray[0].getArea() << endl << endl;


    Circle* r = sample;
    for (int i = 0; i < 3; i++) {
        cout << "포인터로 접근한 배열 " << i << "번의 면적 = " << (circleArray + i)->getArea() << endl;
        cout << "초기화한 sample[" << i << "]번의 면적 = " << r->getArea() << endl;
        r++;
        // -> 연산자의 우선순위가 개높음 주의
    }

    // 빌드의 단계
    // 전처리
    // 컴파일 = 메모리할당(정적)(이른할당)
    // 링크
    // 패키징
    // 실행직전 = 메모리할당(동적)(늦은할당)

    // 동적메모리할당
    // 매 실행 및 시점에서 최적의 조건에서 프로그램을 작동시킬 수 있는 장점이 있음
    // 따라서 크기조절이나 수명관리에 유연함을 지니지만, 메모리누수나 포인터 관리도 힘들고 성능도 저하된다
    
    Circle* p, * q;
    p = new Circle;
    q = new Circle(30);

    p->setRadius(10);
    cout << p->getArea() << "," << q->getArea();

    delete p;
    delete q;
    // delete 포인터변수; *가 없는거 주의!
    // delete 이후 포인터 p는 살아있지만 p가 가르키는 곳에 접근하면 오류가 발생함
    // 또한 배열을 delete할때는 delete [] 포인터변수; 의 문법으로 작성해야 함


    // 여기서부터는 배열의 차이 머시깽 설명
    p = circleArray;
    q = circleArray + 1; // q포인터 변수에 circleArray[1]의 주소값 할당
    cout << endl;
    cout << "circleArray 0번의 주소 = " << p << endl;
    cout << "circleArray 1번의 주소 = " << q << endl;
    cout << "circleArray 0번과 1번의 바이트차이 수 = " << q - p << endl;
    // 뺄셈 결과가 1나오는 이유
    // 출력이 1이 나오는데 이 뜻은 (1 * 객체의 크기) 라는 뜻임 
    // 포인터끼리 연산을 하면 데이터타입을 기준으로 잡고 두 주소 사이 거리를 연산함
    // 즉 객체 1개만큼의 차이가 난다는 뜻

    // 멤버 변수 확인: Circle 클래스 내부에는 int radius;라는 변수가 하나 있지?
    // 메모리 할당: 일반적인 시스템에서 int는 4바이트야. 멤버 함수(getArea, setRadius 등)는 객체마다 생성되는 게 아니라 코드 영역에 따로 존재하기 때문에 객체의 크기에 영향을 주지 않아.
    // 결론: Circle 객체 하나는 int 변수 하나 값인 4바이트만 차지하고, 그래서 주소값이 4씩 차이 나는 거라네.
    // 또한 클래스에 선언된 변수가 늘어날수록 그 변수의 크기만큼 객체의 크기가 늘어남 
    // (다만 메모리정렬과 패딩으로 인해 8의 배수 바이트로 할당될 가능성이 높음)
    // 예: int, double, longlong이면 4+8+8=20이지만 24바이트가 할당될거임

    return 0;
}

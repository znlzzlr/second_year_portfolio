#include <iostream>

using namespace std;

class Circle {
private:
    int radius;

public:
    double getArea();
    void setRadius(int r);

    Circle();
    Circle(int r);
    ~Circle();

};

double Circle::getArea() {
    return 3.14 * radius * radius;
}

void Circle::setRadius(int r) {
    radius = r;
}

Circle::Circle() {
    Circle::radius = 1;
    cout << "생성자 호출, 반지름:" << radius << endl;
}

Circle::Circle(int r) {
    Circle::radius = r;
    cout << "생성자 호출, 반지름:" << radius << endl;
}

Circle::~Circle() {
    cout << "소멸자 호출, 반지름:" << radius << endl;
}




int main() {
    // 4.7 동적할당 
    Circle pizza(30);
    Circle donut; // 스택에 할당, 메모리제거 역순

    Circle* x = new Circle(10);
    Circle* y = new Circle(20);
    Circle* z = new Circle(30); // 힙에 할당, 메모리제거 순서는 개발자 맘대로 (배열로 된 애가 소멸할 때에는 스택처럼(단 스택에 할당은 아님!))

    delete z;
    delete x;
    delete y;

    int radius;
    cout << "반지름을 입력(음수일 때 종료)";

    while (true) {
        cin >> radius;
        if (radius <= 0) { break; }

        Circle* p = new Circle(radius); // 동적할당
        cout << "면적: " << p->getArea() << endl;

        delete p; // 매모리반환
        // 바깥에서 하면 마지막에 할당된 값만 반환되고 그 앞에 남아있는 애들은 누수됨
        // 그래서 포인터들을 배열로 담아두기도 함
    }

    // 4.8? 동적 배열 할당
    Circle* pArray = new Circle[3];
    Circle* q = pArray;

    for (int i = 0; i < 3; i++) {
        cout << i << " 번 배열면적:" << q->getArea() << endl;
        q++;
    }
    delete[] pArray;

    // 배열의 크기를 동적으로 할당
    int n;
    cout << "원하는 원의 개수: ";
    cin >> n;
    if (n <= 0)
        return 0;

    Circle* pAr = new Circle[n];

    int r;
    for (int i = 0; i < n; i++) {
        cout << i << "번의 반지름 입력: ";
        cin >> r;
        pAr[i].setRadius(r);

        cout << i << "번의 배열면적: " << (pAr + i)->getArea() << endl << endl;
    }
    delete[] pAr;


    return 0;
}
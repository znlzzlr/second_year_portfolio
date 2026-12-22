#include <iostream>
#include <cstdio>
using namespace std;

class Circle {
private:
    int radius;

public:
    double getArea();
    void setRadius(int r);
    int getRadius() { return radius; };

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
//    cout << "생성자 호출, 반지름:" << radius << endl;
}

Circle::Circle(int r) {
    Circle::radius = r;
//   cout << "생성자 호출, 반지름:" << radius << endl;
}

Circle::~Circle() {
//    cout << "소멸자 호출, 반지름:" << radius << endl;
}

////////////////////////////////////////////////////////////////////
// 객체 리턴
Circle returnobj() {
    Circle tmp(30); // 반지름 30 객체 생성
    return tmp; // tmp객체가 리턴됨
}

// 주소에 의한 호출
void increase(Circle* c) {
    int r = c->getRadius();
    c->setRadius(r + 1);
}

// 참조에 의한 호출
void increaseCircle(Circle& c) {
    c.setRadius(c.getRadius() + 1);
}

// 참조에 의한 호출2
void swap(int& a, int& b) {
    int tmp;

    tmp = a;
    a = b;
    b = tmp;
}

// 참조 리턴
char c = 'a';

char get() {
    return c;
}

char& find() { // char 타입의 참조 리턴
    printf("현재의 c: %c\n", c);
    return c; // 변수 c에 대한 참조 리턴
    // 변수 c의 별명을 제공하겠다는 뜻 (c공간을 리턴한다는 뜻)
}



int main() {
    Circle apple; // 반지름이 1인 애플객체 생성
    Circle pineapple(30); // 반지름이 30인 파인애플객체 생성

    // 객체의 치환
    apple = pineapple; // 애플의 반지름이 30이 되어버림
    
    // 객체의 리턴
    Circle abc = returnobj(); // returnobj에서 반지름 30객체를 리턴, abc에 치환
    cout << "치환받은 abc객체의 반지름: " << abc.getRadius() << endl; // 30출력

    // 참조
    Circle& reference = abc; // abc객체에 레퍼런스라는 별명을 붙임
    reference.setRadius(100); // 레퍼런스 별명을 통해 abc객체에 접근

    // 참조에 의한 호출
    int m = 2, n = 9;
    swap(m, n); // 서로 값이 바뀌게 됨
    printf("m: %d / n: %d\n", m, n);

    increaseCircle(apple); // 애플을 별명으로 받아 크기를 증가시켰으므로 애플이 31이 됨 (주소로 보낸것과 동일한 기능)
    printf("apple radius: %d\n", apple.getRadius());

    // 참조 리턴
    char a = get(); // a = 'a'가 됨
    // get()-'b'; >> 컴파일 오류 발생
    
    char b = find(); // b = 'a'가 됨
    
    char& refe = find(); // refe는 c에 대한 참조
    refe = 'M'; // c = 'M'
    
    find() = 'b'; // c = 'b'가 됨
    find();

    return 0;
}
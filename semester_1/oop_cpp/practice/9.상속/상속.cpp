#include <iostream>
#include <string>
#include <cstdio>
using namespace std;

class Point {
	int x, y; //한 점 (x,y) 좌표값
public:
	void set(int x, int y) {
		this->x = x; this->y = y;
	}
	void showPoint() {
		cout << "(" << x << "," << y << ")" << endl;
	}
};

class ColorPoint : public Point { // 포인트를 상속받는 컬러포인트 클래스
	string color;// 점의 색 표현
public:
	void setColor(string color) { this->color = color; }
	void showColorPoint();
};

void ColorPoint::showColorPoint() {
	cout << color << ":";
	showPoint(); // 상속받은 Point의 showPoint() 호출
}

int main() {
	Point p; // 기본 클래스의 객체 생성
	ColorPoint cp; // 파생 클래스의 객체 생성
	cp.set(3, 4); // 기본 클래스의 멤버 호출
	cp.setColor("Red"); // 파생 클래스의 멤버 호출
	cp.showColorPoint();
}
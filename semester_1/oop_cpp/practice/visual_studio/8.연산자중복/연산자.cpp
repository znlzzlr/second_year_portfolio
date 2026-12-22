#include <iostream>
#include <stdlib.h>
using namespace std;

class Power {
	int kick;
	int punch;
public:
	Power(int kick = 0, int punch = 0) {
		this->kick = kick; this->punch = punch;
	} // 생성자
	void show();
	Power operator + (Power op2); // + 연산자 함수 선언
	// 객체끼리 더해서 리턴하니까 리턴은 파워, op2는 b로 적용되고 a는 this로 적용됨

	Power& operator += (Power op2); // 참조 리턴을 하기 때문에 &가 사용됨

	Power& operator++ (); // 얘도 return *this가 됨, 얘는 전위임 (++a)
	Power operator++ (int x); // , 얘는 후위임 (a++) 
	// 이처럼 후위는 의미를 지니지 않는 매개변수로 표기만 해줌 (호출할 때 인자를 넣지도 않음 ㅋㅋ)
};

Power Power::operator + (Power op2) {
	// 리턴형 클래스::operator연산자(매개변수리스트)
	Power tmp; // 임시 객체 생성
	tmp.kick = this->kick + op2.kick; // kick 더하기
	tmp.punch = this->punch + op2.punch; // punch 더하기
	return tmp; // 임시 객체(더한애) 리턴
}

Power& Power::operator += (Power op2) {
	kick = kick + op2.kick; 
	punch = punch + op2.punch; 
	return *this; // 자신의 참조리턴 (값의 의한 복사를 피하기 위해)(this는 포인터니까 그 포인터가 가르키는 값의 별명을 리턴)
}

Power Power::operator ++ (int x) {
	Power tmp = *this; // 증가 이전 객체 상태 저장
	kick++;
	punch++;
	return tmp; // 증가 이전의 객체 리턴 (값이 바뀌기 전의 값을 사용한 후 바뀌어야 하니까)
}

// 멤버변수가 아닌 외부함수로 선언된다면 this가 사용이 불가능하므로
// Power operator(Power op1, Power op2){} 의 형태로 정의됨
// 또한 kick과 punch에 접근하기 위해 클래스 내부에 friend로 등록이 필수

void Power::show() {
	cout << "kick=" << kick << ',' << "punch=" << punch << endl;
}



int main() {
	Power a(3, 5), b(4, 6), c;
	c = a + b; // a.operator+(b) 호출됨

	a.show();
	b.show();
	c.show();

	a += b; // a.operator+=(b) 호출됨
	a.show();
	return 0;
}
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

	friend Power operator+(int op1, Power op2); // 2+a의 형태를 계산하는 연산자 함수
	friend Power operator+(Power op1, Power op2);
	friend Power& operator++(Power& op1);
	friend Power operator++(Power& op1, int x);

	Power& operator<<(int x);
};

void Power::show() {
	cout << "kick=" << kick << ',' << "punch=" << punch << endl;
}

// 멤버변수가 아닌 외부함수로 선언된다면 this가 사용이 불가능하므로
// Power operator(Power op1, Power op2){} 의 형태로 정의됨
// 또한 kick과 punch에 접근하기 위해 클래스 내부에 friend로 등록이 필수

Power operator+(int op1, Power op2) {
	Power tmp;
	tmp.kick = op1 + op2.kick;
	tmp.punch = op1 + op2.punch;
	return tmp;
}

Power operator+(Power op1, Power op2) {
	Power tmp;
	tmp.kick = op1.kick + op2.kick;
	tmp.punch = op1.punch + op2.punch;
	return tmp;
}

Power& operator++(Power& op) { 
	// ++a를 정의하는 함수, a자체의 값이 변화해야하므로 참조로 인한 호출이 되어야 함 
	// 참조 리턴인 이유는 >> 참조로 인한 호출로 객체의 별명을 파라미터로 받아와 사용한 후
	// 일반 객체로 리턴을 하면 이 별명을 기반으로 임시 객체를 생성해 리턴하게됨
	// 참조 리턴을 하면 이 별명을 그대로 보내기 때문에 임시 객체 생성없이 원본에 접근이 가능함
	op.kick++;
	op.punch++;
	return op;
}

Power operator++(Power& op, int x) { 
	// a++를 정의하는 함수, a자체의 값이 변화해야하므로 참조로 인한 호출이 되어야하는것은 동일하나 내부에서 생성한 지역객체인 tmp의 값을 리턴하기 때문에 참조리턴을 사용하지 않는다
	// 또한 후위연산자임을 표기하기 위해 int x를 추가적인 파라미터로 갖고있다
	Power tmp = op;
	op.kick++;
	op.punch++;
	return tmp; // 변화되기 전의 op1값을 리턴
}

Power& Power::operator<<(int n) { // return *this와 참조리턴을 강조하는 함수 (얘도 위에서 단항 연산자 한거랑 똑같음 ㅇㅇ)
	kick += n;
	punch += n;
	return *this;
}


int main() {
	Power a(3, 5), b(4, 6), c;
	c = 2 + b; // operator+(2, b)로 작동하여 2+b로 연산됨
	c = a + b;
	++c;
	c++;

	a << 3 << 2 << 1;


	a.show();
	b.show();
	c.show();
	return 0;
}
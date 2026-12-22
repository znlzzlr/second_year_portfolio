#include <iostream>
#include <cstdio>
#include <string>

using namespace std;

/// 스택
template <class T>
class Mystack {
	int tos; // 탑값
	T data[100]; // 와! 데이터를 템플릿으로 받아서 주는대로 받아 처먹을 수 있다!
public:
	Mystack();
	void push(T element); // 매개변수 타입을 템플릿으로 받음 (이름은 element)
	T pop(); // 리턴 타입을 템플릿으로 보냄
};

template <class T> // 매 함수를 서술할 때 템플릿을 명시해줘야하며
Mystack<T>::Mystack() { tos = -1; } // 함수를 서술할 때 범위지정연산자의 클래스 네임<받는 템플릿>:: 의 형식으로 작성해줘야 한다 (이래야 객체 생성할 때 템플릿에 맞춰줄 수 있음)

template <class T>
void Mystack<T>::push(T element) {
	if (tos == 99) { printf("overflow\n"); return; }
	else { data[++tos] = element; }
}

template <class T>
T Mystack<T>::pop() {
	if (tos == -1) { printf("underflow\n"); return T(); } // 리턴을 T타입의 기본생성자로 리턴함 (return T인경우 return int 같은거랑 똑같아서 오류)
	else { return data[tos--]; }
}

/// 포인트 (스택에 저장될 객체 만들 클래스)
class point {
	int x;
	int y;
public:
	point(int x = 0, int y = 0) { 
		this->x = x;
		this->y = y;
	}
	void show() {
		printf("x: %d,y: %d\n", x, y);
	}
};

/// 메인
int main() {
	// 정수형 스택
	Mystack<int> istack; // 정수형을 담는 스택 생성, 객체를 생성할 때 클래스네임<타입> 의 형식으로 선언하는 것을 확인할수 있다
	istack.push(3);
	istack.push(4);
	cout << istack.pop() << endl;

	// 문자형 스택
	Mystack<char>* cstack = new Mystack<char>(); // 문자형을 담는 포인터스택 생성, 맨 뒤의 괄호는 생성자를 호출하는 역할을 한다 (생략해도 됨)
	cstack->push('a');
	cstack->push('b');
	cout << cstack->pop() << endl;
	delete cstack;

	// 객체 스택
	point a(2, 3), b; // 스택에 저장될 포인트 객체 a, b생성
	Mystack<point>* pstack = new Mystack<point>;
	pstack->push(a);   // 객체를 스택에 저장
	b = pstack->pop(); // b가 2, 3으로 변경됨
	b.show();

	// 문자열 스택
	Mystack<string> sstack;
	string s = "C++";
	sstack.push(s);
	sstack.push("home");
	cout << sstack.pop() << endl;

	// 포인터 스택
	Mystack<int*> ipstack; // int*를 저장하는 스택
	int* p = new int[3]; // 정수 3개를 저장하는 포인터 p생성
	for (int i = 0; i < 3; i++) 
		p[i] = i * 10; // 0, 10, 20으로 초기화 (p가 가르키는 곳의 배열에 3개의 값을 넣음)

	ipstack.push(p); // 포인터 푸시 (p가 들어감)
	int* q = ipstack.pop(); // 포인터 팝 (p가 q에 치환됨)

	for (int i = 0; i < 3; i++) 
		cout << q[i] << ' '; // 화면 출력 (q(p)가 가르키는 배열에 저장된 값 3개를 출력)
	cout << endl;
	delete[] p;


	return 0;
}
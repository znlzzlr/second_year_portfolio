#include <iostream>
#include <cstdio>

using namespace std;

class Base {
public:
    virtual void f() = 0; // cout << "Base::f() is called" << endl; (기존 Base의 f코드)
    // virtual >> 실제 가리키는 객체의 함수를 최우선으로 호출하게 만듦
    // 순수 가상 함수 (아예 효용이 없어서 의미가 없는 코드를 =0 으로 만든 것)
    // 이걸 해두면 파생클래스가 전부 동일한 함수(객체만의 f())를 반드시 구현해야 함 (아니면 컴파일 오류발생))
    // 삭제하지 않는 이유가 이 파생 클래스들에 남기는 강력한 강제성임
        
};

class Derived : public Base { // 베이스를 상속받는 드라이브 클래스
public:
    void f() {
        cout << "Derived::f() is called" << endl;
    }

};

int main() {
    Derived d, *pDer;
    pDer = &d; // 동일한 레벨의 치환 (형변환 아님)
    pDer->f(); // 파생 클래스의 f만 호출이 됨! (Base의 f함수도 상속받았으나 무력화됨)

    Base* pBase;  // 베이스 형의 객체 pBase
    pBase = pDer; // 기본 클래스포인터에 파생클래스 형식으로 값을 넣음 (업캐스팅)(파생 클래스가 기본 클래스로 제한되서 저장되는거니까)
    pBase->f(); 
    // 내부 내용물을 파생클래스로 바꿨는데 선언시의 클래스인 기본클래스의 f로 호출이 됨 (내용물이 아닌 껍데기의 함수를 따라가는 괴리 발생)
    // >> virtual 키워드로 인해 껍데기와 관계없이 내용물에 따라 Derived의 f함수가 호출됨
    // >> 기본클래스의 형임에도 파생클래스의 함수에 접근에 성공함

    // 일일히 다운캐스팅하지않고 각 객체의 내용물에 알맞는 함수를 알아서 호출할 수 있음

    return 0;
}
#include <iostream>
#include <cstdio>

using namespace std;

class Person {
private:
    int id;
    char* name;
public:
    Person(int id, const char* name);
    ~Person();
    void changeName(const char* name);

    Person(const Person& p); // const 왜 넣는지 젬미니한테 물어보기
    // 복사생성자
    // 참조자를 활용하여 기동됨
};
Person::Person(int id, const char* name) {
    this->id = id; // id 구분 어려우니 this로 명시

    int len = strlen(name);
    this->name = new char[len + 1]; // NULL이 들어가기 위해 +1한 메모리 공간을 this->name에 제공
    strcpy(this->name, name);
}

Person::~Person() {}
////////////////////////////////////////////////////////////////////////

// 복사생성자 (깊은 복사)
Person::Person(const Person& p) { // p == father
    this->id = p.id; // this는 딸램, p는 애비
    //  this->name = p.name;
    // 이 형태가 가장 기본적인 복사생성자 (포인터의 값까지 동일하다)

    int len = strlen(p.name);
    this->name = new char[len + 1]; // this->name 이 할당될 새로운 메모리 공간을 제공하여
    strcpy(this->name, p.name); // 그 공간에 p의(애비의) name을 복사

    cout << "복사생성자 호출" << endl;
}



void Person::changeName(const char* name) {
    // 복사생성자를 기본으로 사용하면 한쪽의 이름을 바꾸었을 때 반대편도 똑같이 이름이 변해버림
    // 또한 프로그램이 끝나 소멸자가 순서대로 작동하는 시점에 딸램이 먼저 소멸할 시 딸램의 name이 제거되면 그 때 아비의 name도 제거된 상태가 되어버리기 때문에 오류가 터져버림
    // 복사생성자에서 포인터를 동적할당하여 제공해주면 이러한 일이 생기지 않음
}


int main() {
    Person father(1, "Kitae"); // "" 을 사용하면 문자열의 끝에 알아서 \0가 삽입됨
    Person daughter(father); // 복사생성자에 의해 애비랑 동일한 딸램 생성 (그런데 name을 공유하는)

    return 0;
}
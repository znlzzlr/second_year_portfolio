#include <iostream> 
#include <string>
using namespace std; //std::가 없어도 std 이름 공간에 선언된 객체들을 정상적으로 작동시킴

// 함수 != 객체
/*
실체를(인스턴스)를 만들어 내는 기본적인 틀을 클래스라고 부른다
ex) 문자열을 다루는 c++표준클래스, 내장클래스 string
마지 정수선언시의 int처럼 사용되는듯?

ex) 원이라는 클래스에서 반지름에 따라 크기가 다른 원(객체)를 만들어줄 수 있다
*/

int main() {

    std::cout << "Hello World!" << '\n';
    // cout을 나도 만들어서 사용할 수 있기 때문에 구별을 위해 std공간에서 불렀다는것을 명시 > 공간::함수
    // 이런식으로 네임스페이스를 만들어서(이름의 충돌을 방지) 객체를 선언할 수 있음
    // :: 범위 지정 연산자
    // >> 스트림 삽입 연산자(데이터가 들어가고 나오고)(ostream에 구현됨)

    char ch = 'A';
    int no = 100;
    std::cout << ch << ' ' << no << "    " << 3.14 << std::endl << true << '\n';
    //                                               줄바꿈          참(출력값은 1)
    // 여기부터 std 생략

    int width, height;
    cout << "너비를 입력하세요: ";
    cin >> width; //c와 달리 &가 불필요함

    cout << "높이를 입력하세요: ";
    cin >> height;
    // >> 스트림 추출 연산자()

    int area = width * height;
    cout << "사각형의 면적: " << area << '\n';

    cout << "너비, 높이 재입력";
    cin >> width >> height; // 순서대로 width, height에 입력됨
    cout << "새로운 사각형의 면적: " << width * height << endl;

    // 문자열
    // c언어의 문자열은 ch형의 배열인 char을 필요로 하여 계산이 복잡하다. 또한 문자열의 끝에 \0(Null)값이 필요하다
    // 그래서 %s는 출력하는 첫번째주소부터 Null까지 출력하게한다


    char name[11]; //최대 10자
    cout << "이름 입력";
    cin >> name; // 입력 받기, 남은 메모리는 Null값으로 초기화
    cout << "당신의 이름은" << name << "입니다\n";


    string song("Falling in love with you"); // song을 저 문장을 갖는 객체로 선언
    string elvis("Elvis Presley"); // 문자열 elvis에 엘비스 프레슬리 저장
    string singer;

    cout << song + "를 부른 가수는";
    cout << "(힌트 : 첫글자는 " << elvis[0] << ")?"; // elvis[0] = E (배열로 접근가능)

    getline(cin, singer); // singer문자열에 문자열 입력받기
    /*
    cin
    cin.getline과는 달리 클래스에 종속되지 않고 자유롭게 사용 가능한 c의 함수 중 하나
    */
    if (singer == elvis) // 문자열 비교
        cout << "맞았습니다.";
    else
        cout << "틀렸습니다. " + elvis + "입니다." << endl;

    //return 0; (어차피 쓸거니까 주석때려놓자~ 하는 마인드)
}


#include <iostream>
#include <cstdlib>

using namespace std;

class Point {
    int x, y;
public:
    Point(int x = 0, int y = 0) {
        this->x = x;
        this->y = y;
    }
    friend ostream& operator<<(ostream& stream, Point p);
    // cout의 리턴형식은 저렇게 고정임 (참조 필수!) (받은 입력, 혹은 내려는 출력을 받은 cout, cin버퍼들을 그대로 보내줘야하니까)
    friend istream& operator>>(istream& ins, Point& p);
    // cin의 리턴형식은 istream으로 고정임
};

ostream& operator<<(ostream& stream, Point p) {
    cout << "x: " << p.x << ", y: " << p.y;

    return stream;
}

istream& operator>>(istream& ins, Point& p) {
    // 원본의 값이 변화해하기 때문에 참조자로 받아옴
    cout << "xin: ";
    cin >> p.x;
    cout << "yin: ";
    cin >> p.y;
    return ins;
}

int main() {
    Point p(3, 4), s;

    // cout << 15 << "," << 3.14 << 'A'<<endl;
    cout << p << ' ' << "너는 버퍼인가" << endl;

    cin >> s;
    cout << s << endl;

    return 0;
}
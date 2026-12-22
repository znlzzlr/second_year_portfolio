#include "Exp.h"

Exp::Exp(int b, int e) {
    base = b;
    exp = e;
}
Exp::Exp(int b) {
    base = b;
    exp = 1;
}
Exp::Exp() {
    base = 1;
    exp = 1;
}

int Exp::getValue() {
    int res = 1;
    for (int i = 0; i < exp; i++) {
        res *= base;
    }
    return res;
}
bool Exp::equals(Exp x) {
    if (getValue() == x.getValue()) {
        // a객체가 호출했기 때문에 a.getValue라고 작성하지 않음
        // (이미 getValue를 호출하면 자동으로 a거임
        // 매개변수로 받은 x객체의 x.getValue값과 비교
        return true;
    }
    else {
        return false;
    }
}
int Exp::getBase() {
    return base;
}
int Exp::getExp() {
    return exp;
}
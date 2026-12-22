#include <stdio.h>
#include <stdlib.h> // exit함수 사용을 위해
#include <string.h>
#include <Windows.h>


#define MAX_STACK_SIZE 10 // 매크로라고 명명됨, 문자열 - 문자열을 치환(전처리기(cpu가기전의 처리기)가 해줌) (MAX_STACK_SIZE를 10으로 바꿈)

typedef char element; // 맥락의 파악을 편하게 하기 위해, 가독성을 위해 element에 char 기능을 적용
// 앞으로 element는 스택의 성분들을 정의하는데 사용됨 (char이 들어가야하는 스택구조, push로 들어가는 char 데이터(item)들
// 스택 구현에선 element를 int로 정의했지만 여기선 char로 정의했으니 주의
// int로 정의해도 해당 코드에선 문제가 없지만 int로 정의되어있을 때 element를 통해 char을 push할 경우 오류가 발생할 수 있음(push 함수에 element가 사용되기때문)

typedef struct { // StackType을 data배열과 top을 갖는 구조체 선언문으로 적용
    element data[MAX_STACK_SIZE];
    int top;
}StackType;


void init(StackType* top_value) { // 주소를 통해 메모리를 공유받아 받은 파라미터를 top_value으로 활용
    top_value->top = -1; // top_value의 메모리주소를 통해 구조체 멤버인 top에 접근, 값 변경
    return;
}

int is_full(StackType* s) {
    return s->top == MAX_STACK_SIZE - 1;
}

int is_empty(StackType* s) {
    return s->top == -1;
}


void push(StackType* s, element item) {
    if (is_full(s)) { // 오버플로우이면
        printf("꽉찼다 나가라");
        return;
    }
    else {
        //    s -> top++;
        //    s -> data[s -> top] = item;

        s->data[++(s->top)] = item; // ++가 top에 ++를 한 후 top를 활용(item에 push) (++보다 ->가 우선순위가 높아서 괄호 불필요)
        return;
    }

}

element pop(StackType* s) { // int pop == element pop 둘다 동일하게 작동

    if (is_empty(s)) { // 언더플로우 에러체크(안점검사) 
        // s가 이미 포인터주소변수로 받은거니까 &를 붙일 필요가 없는거였음! ㅇㅎ!
        printf("비었다 나가라");
        exit(1); // retrun을 사용하면 int를 무조건 반환해야하기 때문에 exit사용
    }
    else {
        return s->data[s->top--]; // top이 가르키고 있는 data값을 pop하고 top을 1감소
    }
}


// 후위 표기 수식의 계산을 위한 함수
int eval(const char exp[]) {        // 문자열을 바로 매개변수로 받을 때 const라는 예약어를 요구함

    int op1, op2, value;            // pop한 피연산자 2개, 계산값
    int len = (int)strlen(exp);     // 수식 길이
    char ch;                        // 연산자 보관할 장소

    StackType s;                    // 계산에 활용될 스택 구조체 s생성
    init(&s);                       // s.top을 -1로 초기화

    for (int i = 0; i < len; i++) {
        ch = exp[i];                // 배열을 차례대로 읽어나감
        if (ch != '+' && ch != '-' && ch != '*' && ch != '/') { // 사칙연산 걸러내기
            value = ch - '0';       // ch를 숫자로 바꿔먹기
            push(&s, value);        // s에 ch push하기
        }
        else {                      // 연산자일 경우
            op2 = pop(&s);          // 연산할 피연산자들 꺼내오기 (~~해질 값이 먼저 저장이 되기 때문에 op2에 ~~할 값을 저장)
            op1 = pop(&s);

            switch (ch) {           // 계산 후 push
                case '+' :  push(&s, (op1 + op2)); break;
                case '-' :  push(&s, (op1 - op2)); break;
                case '*' :  push(&s, (op1 * op2)); break;
                case '/' :  push(&s, (op1 / op2)); break;
            }
        }
    } // end for


    return pop(&s);
}


int main() {

    int result;
    result = eval("82/3-32*+"); // 계산할 식을 매개변수로 전송

    printf("결과값: %d", result);

    Sleep(3000);
    return 0;
}
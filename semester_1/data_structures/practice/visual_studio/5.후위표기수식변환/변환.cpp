#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// #define MAX_STACK_SIZE 5

typedef int element;

typedef struct {
    element* data;
    int capacity;
    int top;
}StackType;


void init(StackType* top_value) {
    top_value->top = -1;
    top_value->capacity = 1;
    top_value->data = (element*)malloc(sizeof(element));
    return;
}

int is_full(StackType* s) {
    return s->top == s->capacity - 1; // 현재 메모리까지 top이 올라와있으면 풀
}

int is_empty(StackType* s) {
    return s->top == -1;
}


void push(StackType* s, element item) {
    if (is_full(s)) {
        // 여기서 캐퍼시티 사이즈 키우고, data다시 할당해줘야하는 거잖아. 근데 free안 해도 되는건가
        // realloc은 기존 메모리를 free하지 않아도 됨 
        // (기존 메모리 뒤에 공간이 있으면 확장)
        // (기존 메모리 뒤에 공간이 부족하면 free후 다른 곳에 할당)

        s->capacity *= 2; // 스택 크기2배
        s->data = (element*)realloc(s->data, s->capacity * sizeof(element));
        // 함수내부의 s->data: 현재 메모리에 저장된 데이터를 나타내는 주소 (이걸 보고 옮길 데이터를 판단)
        // s->capacity: 새 메모리의 방 개수
        // sizeof(element): 방 한 칸의 크기
        // 함수외부의 s->data: 새로 할당되어 이사간 메모리의 주소를 저장할 곳
    }
        s->data[++(s->top)] = item;
        return;
}

element pop(StackType* s) {

    if (is_empty(s)) {
        printf("비었다 나가라");
        exit(1);
    }
    else {
        return s->data[s->top--];
    }
}

element peek(StackType* s) { // 현재 top이 가르키는 (가장 최근에 저장된) 값을 확인하는 함수
    if (is_empty(s)) {
        printf("비었다 나가라");
        exit(1);
    }
    else {
        return s->data[s->top];
    }
}

///////////////////////////////////////////////////////////////////////////////////////////////////////

// 후위 표기 수식의 계산을 위한 함수
int eval(const char exp[]) {// 문자열을 바로 매개변수로 받을 때 const로 문자열 원본을 보호함
    // 문자열 처리랑 메모리관리에서 문제가 생기기 쉬워서 const를 요구하게 되었음

    // printf("eval is called\n");


    int op1, op2, value;            // pop한 피연산자 2개, 계산값 (value는 int니까 필요하네)
    int len = (int)strlen(exp);     // 수식 길이 저장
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
            case '+':  push(&s, (op1 + op2)); break;
            case '-':  push(&s, (op1 - op2)); break;
            case '*':  push(&s, (op1 * op2)); break;
            case '/':  push(&s, (op1 / op2)); break;
            }
        }
    } // end for
    return pop(&s); // 최종결과 출력
}



// 후위 표기 수식으로 수정을 위한 함수
int prec(char op) { // 연산자에 우선순위를 부여
    switch (op) {
    case '(': case ')': return 0; // 다른 연산자들이 괄호를 빼낼 수 없게 가장 낮게 설정
    case '+': case '-': return 1;
    case '*': case '/': return 2;
    }
}

void infix_to_postfix(const char exp[]) { // 포인터를 배열로 잡았음 (exp가 포인터가 됨) // 이것저것 해보라고 교재에서 꼬아서 넣은듯
    char ch, top_op;                      // 한글자씩 꺼내서 저장할 곳, top값 체크해서 연산자 비교할 변수
    int len = strlen(exp);                // 입력받은 수식 길이 저장
    StackType s;                          // 괄호랑 연산자를 위한 스택 생성 및 초기화
    init(&s);

    char cal[100];
    int x = 0;

    for (int i = 0; i < len; i++) {
        ch = exp[i]; // 식을 순서대로 읽어서 판별할거임

        switch (ch) {
        case '+':case '-':case '/':case '*':                      // 연산자일 경우
            while (!is_empty(&s) && prec(ch) <= prec(peek(&s))) { // 스택이 비어있지 않고 스택 피크의 연산자가 더 상위 연산자이면
                // printf("%c", pop(&s));                            // pop하여 상위 연산자를 프린트
                cal[x++] = pop(&s); // 연산자도 후위표기식에 넣고~
            }push(&s, ch);                                        // 스택의 모든 상위 연산자를 뽑았으면 그제서야 push
            break;

        case '(':
            push(&s, ch); break;      // 좌괄호일시 push
        case ')':
            top_op = pop(&s);         // 우괄호일시 스택 안의 데이터들을 꺼내서 비교할거임
            while (top_op != '(') {   // 괄호 안에 있는 연산자들을 모두 처리할 때까지 실행. 즉 좌괄호 나올때까지 
                // printf("%c", top_op); // 연산자를 싹 pop해서 출력
                cal[x++] = top_op; // 피연산자도 후위표기식에 넣고1~
                top_op = pop(&s);     // top_op 갱신하여 좌괄호까지 찾기
            }break;

        default:              // 피연산자일때
            // printf("%c", ch); // 그냥 그대로 출력
            cal[x++] = ch; // 피연산자도 후위표기식에 넣고2~
            break;
        } //end switch
    } // end for

    

    while (!is_empty(&s)) { // 식을 싹 돌며 검사한 후 스택에 남아있는 연산자들을 모두 출력
        cal[x++] = pop(&s);  
        
   
    }
    cal[x] = '\0';
    printf("%s\n", cal);

    printf("계산 결과: %d", eval(cal));
    // printf("원래 식: %s", exp);
}


int main() {
    char s[100];
    printf("변환&계산할 식 입력: ");
    scanf("%s", s);
    printf("변환된 식: "); 
    infix_to_postfix(s); // 얘는 그냥 프린트만 하는거라서 s가 변하지 않았음

    return 0;
}
#include <stdio.h>
#include <stdlib.h> // exit함수 사용을 위해


#define MAX_STACK_SIZE 5 // 매크로라고 명명됨, 문자열 - 문자열을 치환(전처리기(cpu가기전의 처리기)가 해줌) (MAX_STACK_SIZE를 5로 바꿈)

typedef int element; // 맥락의 파악을 편하게 하기 위해, 가독성을 위해 element에 int 기능을 적용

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


int main() {
    // 선언문 (메모리 요청 및 할당)
    StackType s; // data와 top을 갖는 구조체 s를 생성

    init(&s); // StackType s의 메모리 주소를 파라미터로 전송

    push(&s, 10), push(&s, 20), push(&s, 30);


    int temp = pop(&s);
    printf("pop value is %d\n", temp);


    return 0;
}
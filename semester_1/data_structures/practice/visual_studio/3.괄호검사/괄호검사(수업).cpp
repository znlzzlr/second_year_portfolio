#include <stdio.h>
#include <stdlib.h> // exit함수 사용을 위해
#include <cstring>

#define MAX_STACK_SIZE 5 // 매크로라고 명명됨, 문자열 - 문자열을 치환(전처리기(cpu가기전의 처리기)가 해줌) (MAX_STACK_SIZE를 5로 바꿈)

typedef char element;
// 맥락의 파악을 편하게 하기 위해, 가독성을 위해 element에 int 기능을 적용
// 해당 코드에서는 element가 괄호들이 사용될 것이기 때문에 char로 변경 (이것만 바꿔주면 다른곳 찾아서 바꿔줄 필요가 없음)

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

int check_matching(const char* in) { //const로 선언되었으니까 여기서도 ㅇㅇ
    char ch, open_ch;
    int n = strlen(in); // for문 돌릴 범위 잡아줄 용도

    StackType s;
    init(&s);

    for (int i = 0; i < n; i++) {
        ch = in[i];
        switch (ch) {
        case '(':
        case '{':
        case '[':
            push(&s, ch); break; // 좌괄호라면 스택에 push

        case ')':
        case '}':
        case ']':

            if (is_empty(&s)) {
                return 0; // 좌괄호 자체가 없어서 스택이 비어있으면 아예 컷해버리기
            }
            else {
                open_ch = pop(&s); // 우괄호라면 pop해서 open_ch에 저장 (같은지 비교하려고)
                if ((open_ch != '(' && ch == ')') ||
                    (open_ch != '{' && ch == '}') ||
                    (open_ch != '[' && ch == ']')
                    )
                {
                    return 0; // pop한놈이 스택에 저장되어있던 좌괄호, ch가 이번에 검사하는 우괄호
                }
            } break; // end else, kill switch
        }  // end switch
    } // end for

    if (!is_empty(&s)) { // 다 돌렸는데 스탯이 남아있으면
        return 0;
    }

    return 1;
}

int main() {
    const char* p = "{ A[(i+1)]=0; }"; // 16개의 문자(\0을 포함)를 가진 문자
    // p의 값이 임의로 변경되는 오류가 발생하는 일이 있었음 -> const를 붙여서 바꿀 수 없게 강화함
    //printf("%d\n", sizeof(p)); // 16나옴
    //printf("%d\n", strlen(p)); // 15나옴

    if (check_matching(p)) { // 문자열이 저장된 시작주소를 전송
        printf("%s : 괄호검사 성공\n", p);
    }
    else {
        printf("%s : 괄호검사 실패\n", p);
    }

    return 0;
}
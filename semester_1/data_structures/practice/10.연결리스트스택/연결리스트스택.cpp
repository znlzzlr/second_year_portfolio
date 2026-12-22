#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>


typedef int element;

typedef struct StackNode {
    element data;
    struct StackNode* link;
}StackNode;

typedef struct { // 구조체의 내부에 자기참조를 할 필요가 없기 때문에 굳이 이름을 사용하지 않아도 됨
    StackNode* top; // 노드를 가르킬 top을 선언
}LinkedStackType;

void init(LinkedStackType* s) {
    s->top = NULL; // s구조체의 탑을 NULL로 초기화 함
}

int is_empty(LinkedStackType* s) {
    return (s->top == NULL);
}

void push(LinkedStackType* s, element item) {

    StackNode* temp = (StackNode*)malloc(sizeof(StackNode));
    temp->data = item;

    temp->link = s->top; // top이 직전의 노드를 가르키기 때문에 이번에 들어가는 노드의 링크가 탑 대신 가르켜야 함
    s->top = temp; // 그 후 탑은 이번에 들어온 노드를 가르킴
}

element pop(LinkedStackType* s) {
    if (is_empty(s)) {
        fprintf(stderr, "스택이 비어있음\n"); // 걍 프린트랑 똑같음, 파라미터 딱히 신경 안 써도 됨
        exit(1);
    }
    else {
        StackNode* remove = s->top;

        element temp = s->top->data;
        s->top = s->top->link;

        free(remove);

        return temp;
    }
}

int main() {
    LinkedStackType s; // 포인터가 아님 (주소를 저장하는 top포인터 하나가 들어있음)
    init(&s);

    push(&s, 3); // s에 데이터를 넣는게 아니라 3데이터를 갖는 노드를 만들어서 연결시키는 구조 (s를 보내는 것은 탑값을 조정하기 위해서임)


    push(&s, 4);
    push(&s, 5);
    printf("%d\n", pop(&s));

    return 0;
}
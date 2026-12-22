#include <stdio.h>
#include <stdlib.h> // exit함수 사용을 위해, alloc함수를 위해

typedef int element;
typedef struct {
    element* data; // data는 포인터로 정의됨 (realloc을 통해 메모리 덩어리 자체를 변화시키기 위해)(즉 데이터가 저장된 메모리의 주소를 가르킴)(기존에는 배열로 선언하던것 대체)(아 맞네 원래 배열이였지)
    int capacity;  // 현재 스택 크기 (스택 사이즈가 커져야할 때는 2배를 해서 키울거임)
    int top;
} StackType;

void init_stack(StackType* s) {
    s->capacity = 1;
    s->top = -1;
    s->data = (element*)malloc(sizeof(element)); // 엘리먼트의 주소로서의 값을 명시하기 위해 앞에 malloc *을 추가함
}

int is_full(StackType* s) {
    return s->top == s->capacity - 1; // 탑값이 최고위이체 있으면 1, 아니면 0을 출력 
}

void push(StackType* s, element item) {
    if (is_full(s)) { // 오버플로우 발생시 메모리를 동적으로 할당해서 스택을 확장
        s->capacity *= 2; // 스택 크기 2배 준비
        s->data = (element*)realloc(s->data, s->capacity * sizeof(element));
        // realloc은 기존 메모리를 free하지 않아도 됨 
        // (기존 메모리 뒤에 공간이 있으면 확장)
        // (기존 메모리 뒤에 공간이 부족하면 free후 다른 곳에 할당)
        // 스택의 데이터를 보존한채로 메모리를 할당

        // s->data: 현재 메모리에 저장된 데이터를 나타내는 주소 (이걸 보고 옮길 데이터를 판단)
        // s->capacity: 새 메모리의 방 개수
        // sizeof(element): 방 한 칸의 크기
        
    }
    s->data[++(s->top)] = item;
}


int main() {

    StackType s;
    init_stack(&s);
    push(&s, 1);
    push(&s, 2);
    push(&s, 3);

    return 0;
}
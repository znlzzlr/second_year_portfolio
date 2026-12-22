#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>


int top = -1;

void push(int stack[], int data) {
    if (top == 99) { // 스택이 다 차있었을 때
        printf("스택이 가득 찼습니다.\n--------------------\n");
        return;
    }
    else { // 스택에 값 넣기
        top++;
        stack[top] = data;
        printf("--------------------\n");
    }
}

void pop(int stack[]) {

    if (top == -1) { // 스택이 비어있을 때
        printf("스택이 비어있습니다.\n--------------------\n");
        return;
    }
    else { // 출력하기
        printf("출력: %d\n--------------------\n", stack[top]);
        top--;
    }
}


int main() {

    int stack[100] = { 0, }; // 스택
    char input[10] = {  }; // 스택 조작할 입력 만들기

    printf("stop: 종료\npush: 데이터 입력\npop: 데이터 출력\n\n입력: ");

    scanf("%s", input);

    printf("\n");
    while (strcmp(input, "stop") != 0) { // stop이 입력될때까지 작동
        if (strcmp(input, "push") == 0) {
            int data = 0; // push할 데이터
            printf("push할 데이터 입력: ");
            scanf("%d", &data); // 데이터 입력받기
            push(stack, data);  // 데이터 입력 
        }
        else if (strcmp(input, "pop") == 0) {
            pop(stack); // 데이터 출력하기
        }
        else {
            printf("잘못된 입력입니다.\n--------------------\n");
        }

        printf("stop: 종료\npush: 데이터 입력\npop: 데이터 출력\n\n입력: ");
        scanf("%s", input); // 조작 다시 입력받기
        printf("\n");

    }

    return 0;
}


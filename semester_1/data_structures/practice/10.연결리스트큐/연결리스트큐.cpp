#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>


typedef int element;

typedef struct QueueNode{
    element data;
    struct QueueNode* link;
}QueueNode;

typedef struct { 
    QueueNode* rear;
    QueueNode* front;
}LinkedQueueType;

void init(LinkedQueueType* s) {
    s->rear= NULL; 
    s->front = NULL;
}

int is_empty(LinkedQueueType* s) {
    return (s->rear == s->front);
}

void enqueue(LinkedQueueType* s, element item) {

    QueueNode* temp = (QueueNode*)malloc(sizeof(QueueNode));
    temp->data = item;
    temp->link = NULL;

    if (is_empty(s)) {
        s->rear = temp;
        s->front = temp;
    }

    s->rear->link = temp;
    s->rear = temp;
}

element dequeue(LinkedQueueType* s) {
    if (is_empty(s)) {
        fprintf(stderr, "큐가 비어있음\n");
        exit(1);
    }
    else {
        QueueNode* remove = s->front;

        element temp = s->front->data;
        s->front = s->front->link;

        if (s->front == NULL) {
            s->rear = NULL; // 하나뿐인 데이터를 출력하여 공백상태가 되었을 때 rear를 초기화
        }

        free(remove);

        return temp;
    }
}

int main() {

    return 0;
}
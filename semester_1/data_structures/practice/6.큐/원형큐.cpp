#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#define MAX_QUEUE_SIZE 5


typedef int element;
typedef struct {
    element data[MAX_QUEUE_SIZE];
    int front, rear;
}QueueType;

void init_queue(QueueType* q) {
    q->front = q->rear = 0;
    // 프론트와 리어의 값은 0 ~ 4만 순환하게 됨
}

int is_full(QueueType* q) {
    return (q->rear + 1) % MAX_QUEUE_SIZE == q->front;
    // 리어에 +1했을 때 프론트랑 만난다면 (나머지를 쓰는 이유는 리어가 맨 뒤에, 프론트가 0번에 있을 경우를 위해
}

int is_empty(QueueType* q) {
    return q->front == q->rear;
    // 리어가 프론트랑 만났다면 (출력 다 해서 프론트랑 리어랑 겹친 상태
}

void enqueue(QueueType* q, element item) {
    // 큐에 데이터 입력
    if (is_full(q)) {
        printf("꽉찼다 나가라");
        return;
    }
    q->rear = (q->rear + 1) % MAX_QUEUE_SIZE;
    // 리어의 값을 증가시키고
    q->data[q->rear] = item;
    // 증가시킨 그 위치에 아이템을 넣기
}

int dequeue(QueueType* q) {
    // 큐에서 데이터 출력
    if (is_empty(q)) {
        printf("비었다 나가라");
        exit(1);
    }
    q->front = (q->front + 1) % MAX_QUEUE_SIZE;
    // 프론트의 값을 증가시키고
    return q->data[q->front];
    // 증가시킨 그 위치의 값을 리턴
}

int main() {
    QueueType queue;
    init_queue(&queue);


    printf("-- 데이터 삽입 테스트 --\n");
    for (int i = 1; i <= 4; i++) {
        enqueue(&queue, i * 100);
        printf("enqueue(%d) | rear: %d\n", i * 100, queue.rear);
    }
    // MAX가 5니까 4개까지
    printf("현재위치 >> front: %d | rear: %d\n", queue.front, queue.rear);
    enqueue(&queue, 50); 
    // 5번째는 터짐

    printf("\n-- 데이터 추출 테스트 --\n");
    while (!is_empty(&queue)) {
        printf("dequeue() -> %d | front: %d\n", dequeue(&queue), queue.front);
    }
    

    return 0;
}
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#define MAX_HEAP_SIZE 1000


typedef struct {
    int key; // 배열에 들어갈 각각의 값을 구조체 element로 정의
    // 해당 방식으로 element를 정의할 경우, 추가적인 데이터를 담거나 관리하기 훨씬 편해짐 (ex: 이름 관련 데이터, 성적 관련 데이터를 추가할 수 있음)
}element;

typedef struct
{
    element heap[MAX_HEAP_SIZE];
    int heap_size; // 힙트리에 들어있는 데이터의 양 (배열의 인덱스 번호)
}HeapType;

// 힙트리 동적생성
HeapType* create() {
    return (HeapType*)malloc(sizeof(HeapType)); // 동적할당: (형식명시)malloc(크기지정)
}

// 메모리 초기화
void init(HeapType* h) {
    h->heap_size = 0;
}

// 힙트리에 element 삽입
void insert_max_heap(HeapType* heap, element item) {
    int i = ++heap->heap_size; // 얘를 기준으로 힙의 위치들을 비교하며 내려감
    heap->heap[heap->heap_size] = item; // 일단 아이템을 넣고 생각하자 (배열을 순서대로 쭉쭉 채우면 자연스럽게 완전 이진트리로 구성됨)(heap_size를 증가시키며)

    while (i > 1 && heap->heap[i].key > heap->heap[i / 2].key) { // 2번과 1번이 비교될 때 && 들어간 값과 그 인덱스의 절반이 더 클 때   


        element temp = heap->heap[i];    // 값
        heap->heap[i] = heap->heap[i / 2]; // 바꾸
        heap->heap[i / 2] = temp;          // 기

        i /= 2; // i를 반띵 때려서 다음 부분들을 비교
    };
}

// 수업 인서트 함수 
// 내거는 swap방식, 수업은 밀어내기 방식의 차이가 있고, temp를 생성하지 않는 차이가 있음
// >> 매 방식 swap 및 temp 생성에서 비효율이 발생 (swap은 3번의 할당, 밀어내기는 1번의 할당이기 때문)

// 수업에서는 아이템의 키와 i/2의 키를 비교하여 판정하고, 판정 및 교환이 끝났을 때 값을 저장하는 형태    
void insert_max_heap_class(HeapType* h, element item) {
    int i = ++h->heap_size; // 힙사이즈 증가 및 현재 꼬리위치 인덱싱
     
    while (i != 1 && item.key > h->heap[i / 2].key) { // 조건문
        h->heap[i] = h->heap[i / 2]; // 기존에 존재하던 부모노드를 자식 위치로 내림 (i/2의 위치는 비워두(무시하)다가 추후 아래에서 넣음) (조건문 내부)
        i /= 2; // i를 반띵 때려서 다음 부분들을 비교
    };
    h->heap[i] = item; // 이후 알맞은 위치에 들어감
}

// 삭제 함수 (만들다 머리가 터졌대! 머리를 두드려요!)
element delete_max_heap(HeapType* heap) {
    element item = heap->heap[1];

    heap->heap[1] = heap->heap[heap->heap_size]; // 맨 마지막에 있는 놈을 맨 위로 올림 (완전이진트리 유지)
    int i = 1;
    int child = 2;
    while (i * 2 <= heap->heap_size && (heap->heap[i].key < heap->heap[i * 2].key) || (heap->heap[i].key < heap->heap[i * 2 + 1].key)) {

        element temp = (heap->heap[i * 2].key > heap->heap[i * 2 + 1].key) ? heap->heap[i * 2] : heap->heap[i * 2 + 1];

        i *= 2;
    };

    heap->heap_size--;
    return item;
}

// 수업 삭제 함수
element delete_max_heap_class(HeapType* h) {
    element item = h->heap[1]; // 맨 위의 루트(추출 대상)을 잠시 보관

    element temp = h->heap[h->heap_size--]; // 힙사이즈를 줄이면서, 막내를 지정
    int parent = 1; // 초기값은 가장 꼭대기
    int child = 2;


    // 맨 마지막에 있는 놈을 맨 위로 올림 (완전이진트리 유지), 그 후 비교하면서 내려감 (해당 코드에서는 넣고 내려가는게 아닌 아래있는 놈들을 머리끄댕이 잡아서 올려놓고 아래에 맞는 자리에 들어감)

    while (child <= h->heap_size) { // 적어도 왼쪽자식은 존재하는지 체크 (child는 해당 루트의 왼쪽 자식을 가르키므로)
        if (child < h->heap_size && h->heap[child].key < h->heap[child + 1].key) { // 좌우 자식비교를 하여 (heap_size를 통해 우측 자식 존재 판별(child+1이 해당 루트의 우측 자식을 가르키므로)
            child++; // 더 큰 자식(루트)를 선택
        }

        if (temp.key >= h->heap[child].key) break; // 만약 템프가 현재 비교하는 자식들보다 크다면 루프를 탈출 (이후 해당 위치에 값을 삽입)

        // 뭐냐 여기 왜 차일드에 있는 놈 패런트로 끌고 올라오는거 없냐
        h->heap[parent] = h->heap[child];

        parent = child; // 더 내려가기
        child *= 2;

    }
    h->heap[parent] = temp; // 최종 확정된 위치에 템프를 삽입하고

    return item; // 추출대상 리턴
}


// 최소힙 인서트 함수
void insert_least_heap_class(HeapType* h, element item) {
    int i = ++h->heap_size;

    while (i != 1 && item.key < h->heap[i / 2].key) { // 부등호만 수정
        h->heap[i] = h->heap[i / 2];
        i /= 2;
    };
    h->heap[i] = item;
}


// 최소힙 딜리트(프린트)함수
element delete_least_heap_class(HeapType* h) { // 반환형 수정
    if (h->heap_size < 1) { // 힙에 들어있는게 없을 경우
        printf("heap is empty: 0\n");
        return h->heap[1];
    }
    
    element item = h->heap[1]; // 맨 위의 루트(추출 대상)을 잠시 보관

    element temp = h->heap[h->heap_size--]; 
    int parent = 1; 
    int child = 2;


    while (child <= h->heap_size) { 
        if (child < h->heap_size && h->heap[child].key > h->heap[child + 1].key) { // 부등호 수정
            child++;
        }

        if (temp.key <= h->heap[child].key) break; // 부등호 수정

        // 뭐냐 여기 왜 차일드에 있는 놈 패런트로 끌고 올라오는거 없냐
        // 내가 수업에서 빼먹었나 제일 중요한거 빼먹고
        h->heap[parent] = h->heap[child];

        parent = child; 
        child *= 2;

    }
    h->heap[parent] = temp; 

    printf("the least heap item is: %d\n", item.key);
    // 어쨌든 문제는 이 아이템.키 에서 문제가 터진다는건데에

    return item;
}
/*
아니 전부 개빨리됐는데 출력이 개판이네 이거 왜 이러냐
왜 똑같은게 자꾸 나오는데
와 왜 터지는건지도 모르겠다
일관성도 없냐 뭔

*/


// 힙출력
void printheap(HeapType* heap) {
    for (int i = 1; i < heap->heap_size + 1; i++) {
        if (i <= heap->heap_size)
            printf("[%d]", heap->heap[i].key);
        else
            printf("0");
    }
    printf("\n");
}

void task_print_heap(HeapType* h, int gaesu) {
    element temp;
    
    // 입력
    for (int i = 0; i < gaesu; i++) {
        printf("input the heap item: ");
        scanf("%d", &temp.key);
        if (temp.key == 0) {
            delete_least_heap_class(h);
            
        }
        else if (temp.key == 1234567890) {
            printheap(h);
        }
        else
        {
            insert_least_heap_class(h, temp);
        }

    }

    // printheap(h);

}



int main() {
    HeapType* heap;

    heap = create(); // 동적으로 메모리 할당 후 포인터 변수에 저장
    init(heap);

    int input = 0;
    
    printf("task times: ");
    scanf("%d", &input);
    task_print_heap(heap, input);


    /*
    element e1 = { 10 };
    element e2 = { 5 };
    element e3 = { 30 };


    insert_least_heap_class(heap, e1);
    insert_least_heap_class(heap, e2);
    insert_least_heap_class(heap, e3);

    printf("최상위 우선순위 값: %d\n", heap->heap[1].key);

    printheap(heap);

    element e4 = delete_max_heap(heap);
    element e5 = delete_max_heap(heap);
    */


    return 0;
}
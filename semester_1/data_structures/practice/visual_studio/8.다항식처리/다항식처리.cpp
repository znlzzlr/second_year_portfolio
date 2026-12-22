#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// 항
typedef struct ListNode {
    int coef; // 계수
    int expon; // 지수
    struct ListNode* link; // 링크
}ListNode;

// 다항식 정보
typedef struct ListType {
    int size; // 노드 총 개수
    ListNode* head; // 헤드 노드 
    ListNode* tail; // 마지막 노드
}ListType;

// 정보리스트를 동적할당하여 값을 초기화 및 리턴하는 함수 (포인터에 저장받을 수 있도록)
ListType* create() { 
    ListType* plist = (ListType*)malloc(sizeof(ListType));
    plist->size = 0;
    plist->head = NULL;
    plist->tail = NULL;
    return plist; // 만든 정보용 리스트를 리턴하여 저장
}

// 노드(항) 추가하는 함수
void insert_last(ListType* plist, int coef, int expon) { // 순서대로 정보리스트, 계수값, 지수값
    ListNode* tmp = (ListNode*)malloc(sizeof(ListNode)); // 연결해줄 새로운 노드 동적할당 (다항식 값을 갖는 노드)
    tmp->coef = coef;
    tmp->expon = expon;
    tmp->link = NULL; // 생기는 노드는 꼬리에 붙을거니까 링크가 널값임

    if (plist->head == NULL)       // 첫번쨰로 입력되는 노드라면
        plist->head = tmp;         // 헤드를 템프로 설정
    else                             // 그 이후에 입력되는 노드라면
        plist->tail->link = tmp; // 가장 최근에 들어온 노드의 링크를 템프로 설정 (기존 노드에 새로 생성된 노드를 연결)

    plist->tail = tmp;             // 이후 테일을 템프로 재설정 (꼬리를 갱신)
    plist->size++;                 // 크기 증가
    return;
}

// 다항식 서로 더하는 함수
void poly_add(ListType* plist1, ListType* plist2, ListType* plist3) {
    ListNode* a = plist1->head;
    ListNode* b = plist2->head;
    int sum;

    while (a && b) { // (a != NULL && b != NULL)과 동일 (c문법)
        if (a->expon == b->expon) { // 두 항의 지수가 동일할 시
            sum = a->coef + b->coef;
            if (sum != 0)insert_last(plist3, sum, a->expon);
            a = a->link;
            b = b->link;
        }
        else if (a->expon > b->expon) { // a의 항이 더 클때
            insert_last(plist3, a->coef, a->expon);
            a = a->link;
        }
        else { // b의 항이 더 클때
            insert_last(plist3, b->coef, b->expon);
            b = b->link;
        }
    }

    for (; a != NULL; a = a->link) // 어느 한쪽이 널을 만나 남은것들 plist3에 보내기
        insert_last(plist3, a->coef, a->expon);
    for (; b != NULL; b = b->link)
        insert_last(plist3, b->coef, b->expon);


    return;
}

// 리스트가 현재 역순으로 저장이 되므로 (가장 나중에 들어간 애가 가장 상위 헤드) 그걸 뒤집는 함수
ListNode* reverse(ListNode* head) { 
    ListNode* p, * q, * r; // 교환에 활용할 노드용 포인터들 생성

    p = head; // p: 아직 처리하지 않은 '남은 리스트'의 시작점 (가이드)
    q = NULL; // q: 현재 방향을 꺾고 있는 '작업 대상' 노드
    r = NULL; // r: 이미 방향 전환을 완료한 '새로운 리스트'의 머리

    while (p != NULL) { // p가 끝까지 돌때까지
        r = q; // r을 q로 변경 (r은 직전에 작업했던 노드를 가져와서 그 앞에 쌓게함)(즉 r의 뒤쪽에는 순서가 바뀐 애들이 쌓여있음)
        q = p; // q를 p로 변경 (q가 가장 앞에 있는 노드를 잡아서 q->link = r을 통해 뒤쪽으로 보낼거임)
        p = p->link; // p는 다음 루프를 위해 다음번에 가장 앞번이 될 노드로 변경
        q->link = r; // 현재 앞쪽에 있는 노드를 들어서 꼬리를 뒤쪽에 있는 r에 붙여버림 (이러면 q노드 뒤는 싹 뒤집혀 정리가 완료된 상태)

    }
    return q; // 가장 앞에있는 노드를 가르키는 q, 즉 헤드를 반환
}

// 다항식에 상수 넣은 값 산출
int poly_calc(ListType* plist, int value) { 
    ListNode* p = plist->head;
    int tmp = 0;
    int sum = 0;

    while (p != NULL) {
        tmp = 1;

        for (int i = 0; i < p->expon; i++) {
            tmp *= value;
        }

        sum += tmp * p->coef;
        p = p->link;
    }

    return sum;
}

// 다항식 출력
void print_poly(ListType* plist) { 
    ListNode* p = plist->head;
    if (p == NULL) return;

    printf("다항식: %d(x^%d)", p->coef, p->expon);
    p = p->link;

    while (p != NULL) {
        if (p->coef >= 0)
            printf("+%d(x^%d)", p->coef, p->expon);
        else
            printf("%d(x^%d)", p->coef, p->expon);
        p = p->link;
    }
    printf("\n");

}

// 다항식 입력받는 함수
int make_poly(ListType* plist) {
    int input;
    int coef, expon;

    printf("계수 입력: ");
    scanf("%d", &coef);
    printf("지수 입력: ");
    scanf("%d", &expon);

    insert_last(plist, coef, expon);

    printf("다음 항을 넣으려면 1, 입력을 종료하려면 0 입력: ");
    scanf("%d", &input);
    printf("\n");
    return input;
}

int main() {

    

    ListType* list1, * list2, * list3; // 정보 리스트를 가르킬 포인터 생성
    list1 = create(); // 정보리스트들을 각각 생성, 초기화 후 포인터에 할당, 각각의 리스트들이 각각의 다항식의 정보를 받을거임
    list2 = create();
    list3 = create();
    int input = 1;

    // 다항식 입력
    printf("첫번째 다항식 입력\n");
    while (input != 0) {
        input = make_poly(list1);
    }

    printf("두번째 다항식 입력\n");
    do {
        input = make_poly(list2);
    } while (input != 0);


    /*
    insert_last(list1, 3, 12);
    insert_last(list1, 2, 8);
    insert_last(list1, 1, 0);

    insert_last(list2, 8, 12);
    insert_last(list2, -3, 10);
    insert_last(list2, 10, 6);
    */

    // list3->head = reverse(list3->head);

    poly_add(list1, list2, list3);

    print_poly(list3);

    srand(time(NULL));
    int a, b, c;
    a = rand() % 11;
    b = rand() % 11;
    c = rand() % 11;
    int value[3] = { a, b, c };
    for (int i = 0; i < 3; i++) {
        printf("%d: ", i + 1);
        printf("x = %2d일 때 결과값: %d\n", value[i], poly_calc(list3, value[i]));
    }

    return 0;
}

#include <stdio.h>
#include <stdlib.h>

typedef int element;
typedef struct ListNode {
    element data;
    struct ListNode* link;
}ListNode;

void print_list(ListNode* head) {
    for (ListNode* p = head; p != NULL; p = p->link) {
        // p를 헤드로 설정, p가 null이 아닌 동안, p를 p의 링크로 변경 (가르키는 주소로 가서 걔를 탐색)
        printf("%02d->", p->data); // 현재 탐색하는 p의 데이터를 출력
    }
    return;
}

void print_list_recur(ListNode* head) { // 재귀적으로 구현한 프린트
    ListNode* p = head;
    if (p != NULL) {
        printf("%d->", p->data);
        print_list_recur(p->link);
    }
}

ListNode* insert_first(ListNode* head, element value) { // 헤드를 이중포인터로 만들어서 쓰는게 더 깔끔하고 직관적일듯
    ListNode* p = (ListNode*)malloc(sizeof(ListNode)); // 새로운 노드를 동적할당 및 이를 가르키는 주소를 포인터 p에 삽입
    p->data = value; // 새 노드에 값을 넣고
    p->link = head; // 새 노드의 링크를 기존 헤드를 가르키는 주소로 바꾼 뒤 (새로운 노드가 기존의 노드를 가르키게 됨)
    head = p; // 새 노드를 헤드노드로 만들어버림 (값과 링크는 각각 value, 기존의 헤드의 주소)

    return head; // 새로만든 헤드를 반환, 메인에서 헤드가 가장 최근에 들어간 노드로 바뀜
}

ListNode* delete_first(ListNode* head) {
    ListNode* removed; // 헤드를 제거할 공간 생성
    if (head == NULL) return NULL; // 이미 싹 비어있으면 NULL리턴
    removed = head; // 리무브에 현재 헤드 저장
    head = removed->link; // 헤드를 그 이전 노드(링크로 접근)로 설정
    free(removed); // 기존 헤드(리무브)를 free
    return head; // 새로운 헤드를 리턴
}

ListNode* search_list(ListNode* head, element x) { // head를 받아서 x를 탐색, 만약 있으면 그 x의 주소를 반환, 없으면 NULL을 반환
    ListNode* p = head;

    while (p != NULL) { // 노드 끝까지 돌음 (첫번째 노드의 링크 = NULL)
        if (p->data == x) {
            return p; // 찾으면 그 노드의 주소를 리턴
        }
        p = p->link; // p를 다음 노드로 바꾸어서 다시 탐색
    }
    return NULL;
}

ListNode* concat_list(ListNode* head1, ListNode* head2) {
    if (head1 == NULL) return head2; 
    else if (head2 == NULL) return head1; // 합치려는 리스트가 하나만 있는 경우들

    else {
        ListNode* p = head1; // 헤드1 복사 (주소를 복사해서 사용)
        while (p->link != NULL) {
            p = p->link; // 헤드1의 끝을 찾아감
        }
        p->link = head2; // 그 끝에 헤드2를 붙여버림
        return head1;
    }
}

ListNode* reverse(ListNode* head) { // 리스트가 현재 역순으로 저장이 되므로 (가장 나중에 들어간 애가 가장 상위 헤드) 그걸 뒤집는 함수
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


int main() {

    ListNode* head = NULL;
    head = insert_first(head, 10);
    head = insert_first(head, 20);
    head = insert_first(head, 30);
    head = insert_first(head, 40);
    head = insert_first(head, 50);
    head = insert_first(head, 60);

    head = delete_first(head);

    int n = 30;
    if (search_list(head, n) != NULL) {
        printf("%d 데이터가 리스트에 존재합니다\n", n);
    }
    else {
        printf("%d 데이터가 리스트에 존재하지 않습니다\n", n);
    }

    n = 7;
    if (search_list(head, 7) != NULL) {
        printf("%d 데이터가 리스트에 존재합니다\n", n);
    }
    else {
        printf("%d 데이터가 리스트에 존재하지 않습니다\n", n);
    }

    ListNode* head2 = NULL; // 연결할 리스트
    head2 = insert_first(head2, 70);
    head2 = insert_first(head2, 80);
    head2 = insert_first(head2, 80);

    ListNode* total = concat_list(head, head2);

    total = reverse(total);

    print_list_recur(total);

    return 0;
}
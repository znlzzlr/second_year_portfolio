#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <conio.h>

typedef char element[10];

typedef struct ListNode{
    element data;
    int hp;
    struct ListNode* link;
}ListNode;

ListNode* insert_first(ListNode *head, const element data) { // 문자열 받는거니까 const
    ListNode* node = (ListNode*)malloc(sizeof(ListNode));
    strcpy(node->data, data); // data에 입력받은 이름 복사
    node->hp = 3;

    if (head == NULL) { // 첫번쨰 노드일시
        head = node;
        node->link = head; // 자기자신에게 순환
    }
    else {
        node->link = head->link; // 새 노드의 링크를 이전 노드로 연결
        head->link = node; // 헤드의 링크를 새 노드에 연결
    }
    return head;
}

void init(int shot[]) {
    for (int i = 0; i < 7; i++) {
        shot[i] = 0;
    }
    int p = rand() % 7;
    shot[p] = 1;
    // printf("////////////////////////////\n");
    // printf("현재 총알은 %d번째에 있습니다\n", p + 1);
    // printf("////////////////////////////\n\n");
}

int hp(ListNode* p) {
    p->hp--;
    if (p->hp == 0) {
        printf("%s가 사망하였습니다\n\n", p->data);
        return 1;
    }
    else {
        printf("현재 %s의 남은 체력은 %d입니다\n\n",p->data, p->hp);
    }
    return 0;
}

int trigger(int shot[], ListNode *turn, int *times) {

    int p = rand() % 7;

    int flags;

    if (shot[p] == 1/*shot[*times]*/) {
        printf("발사되었습니다\n");

        flags = hp(turn);
        init(shot);
        *times = -1;
        if (flags)
            return 1;
    }
    else {
        printf("불발되었습니다\n\n");
    }
    return 0;
}



int main() {
    srand(time(NULL));

    char command;

    int shot[7];
    init(shot);

    int game = 0;
    int flag = 0;

    ListNode* head = NULL;
    head = insert_first(head, "KIM");
    head = insert_first(head, "PARK");
    head = insert_first(head, "CHOI");

    // 3명을 순환해서 출력할 코드
    ListNode* p = head;
    while (game == 0){
        printf("현재 차례는: %s\n", p->data);

        game = trigger(shot, p, &flag);
        flag++;

        p = p->link; // 다음 사람노드로 이동

        _getch();
    }

    return 0;
}

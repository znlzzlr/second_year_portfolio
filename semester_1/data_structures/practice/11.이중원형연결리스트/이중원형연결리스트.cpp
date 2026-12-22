#include <stdio.h>
#include <stdlib.h>

typedef int element;
typedef struct DListNode {	// 이중연결 노드 타입
	element data;
	struct DListNode* llink;
	struct DListNode* rlink;
} DListNode;

// 이중 연결 리스트를 초기화 (초기화시 각 링크들이 자신을 가르키게 됨))
void init(DListNode* phead)
{
	phead->llink = phead;
	phead->rlink = phead;
}

// 이중 연결 리스트의 노드를 출력
void print_dlist(DListNode* phead)
{
	DListNode* p;
	for (p = phead->rlink; p != phead; p = p->rlink) { // 끝나는 조건이 자기자신(더미헤드)으로 돌아왔을 타이밍임
		printf("<-|%d|-> ", p->data);
	}
	printf("\n");
}

// 새로운 데이터를 노드 before의 오른쪽에 삽입한다. (그런데 before는 항상 head만 들어오잖음)
// 암튼 현재 비포가 헤드로 고정되어있기 때문에 기존에 있던 애들이 뒤로 밀리면서 새 노드가 맨 앞에 붙는 형태임
void dinsert(DListNode* before, element data)
{
	DListNode* newnode = (DListNode*)malloc(sizeof(DListNode)); // 노드 만들고~
	newnode->data = data;			// 데이터 넣어주고
	newnode->llink = before;		// 새 노드의 좌측링크를 비포에 연결 (비포의 오른쪽에 연결하는거니까)
	newnode->rlink = before->rlink; // before의 rlink가 직전에 생성된 노드를 의미함 (즉 방금전에 비포에 붙은 오른쪽 노드)
	before->rlink->llink = newnode; // 기존의 이전노드의 다음노드의 좌측링크를 새 노드에 연결 (이전 노드를 가르키던게 중간에 들어온 새 노드를 가르키게 됨)
	before->rlink = newnode;		// 기존의 이전노드의 우측링크를 새 노드에 연결
}

// 노드 removed를 삭제한다.
void ddelete(DListNode* head, DListNode* removed)
{
	if (removed == head) return;			// 연결리스트의 뼈대가 되는 더미헤드는 냅두기 (이건 메인에서 해제할거임)
	removed->llink->rlink = removed->rlink; // 사라질 노드의 좌측노드의 우측링크를 사라직 노드의 우측노드로 변경 (사라질 노드의 링크들을 남을 노드들에 넘겨주는 형태)
	removed->rlink->llink = removed->llink; // 사라질 노드의 우측노드의 좌측링크를 사라질 노드의 좌측노드로 변경
	free(removed); // 노드 삭제
}

// 이중 연결 리스트 테스트 프로그램
int main(void)
{
	// 해당 코드에서 head는 노드의 성격이 아닌 리스트를 나타내는 일종의 앵커역할임(더미헤드)
	DListNode* head = (DListNode*)malloc(sizeof(DListNode));
	
	// 초기화시 링크가 자기 자신을 가르키는 원형의 형태로 구성됨	
	init(head); 

	printf("추가 단계\n");
	for (int i = 0; i < 5; i++) {
		// 헤드 노드의 오른쪽에 삽입
		dinsert(head, i);
		print_dlist(head);
		// 근데 이렇게 하면 계속 더미헤드의 바로 오른쪽에만 생기니까 숫자가 역수로 들어가는데 (역순이 됨)
		// 만약 정순서로 값을 넣고싶다면 rlink가 아니라 head의 llink(가장 마지막 노드)로 접속해서 거기서 추가하면 됨
	}

	printf("\n삭제 단계\n");
	for (int i = 0; i < 5; i++) {
		print_dlist(head);
		ddelete(head, head->rlink);
	}

	free(head); // 마지막 앵커헤드는 메인에서 관리함
	return 0;
}
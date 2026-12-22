#include <stdio.h>
#include <stdlib.h>

#define MAX_HEAP_SIZE 30

// 허프만 트리를 구성하는 구조체 (트리단위로 노드에 들어가야하기 때문에)
typedef struct TreeNode {
    int weight; // 노드의 값 (해당 노드의 자식들의 총 빈도수를 나타낼 값)
    char ch;    // 원본 노드일 시 본인의 문자정보를 보관해야함
    struct TreeNode* left; // 자기참조 구조체 형태
    struct TreeNode* right;
}TreeNode;

typedef struct
{
    TreeNode* ptree; // 허프만 트리가 인서트되었을 때, 그 허프만 트리를 가르킬 포인터
    char ch;  // char
    int key;  // 빈도수
} element;

typedef struct
{
    element heap[MAX_HEAP_SIZE];
    int heap_size;
} HeapType;


// 힙 할당
HeapType* create()
{
    return (HeapType*)malloc(sizeof(HeapType));
}

// 힙 초기화
void init(HeapType* h)
{
    h->heap_size = 0;
}

// 최소힙 인서트
void insert_min_heap(HeapType* h, element item)
{
    int i = ++h->heap_size;
    while (i != 1 && item.key < h->heap[i / 2].key)
    {
        h->heap[i] = h->heap[i / 2];
        i /= 2;
    }
    h->heap[i] = item;
}

// 최소힙 딜리트
element delete_min_heap(HeapType* h)
{
    element item = h->heap[1];
    element temp = h->heap[h->heap_size--];

    int parent = 1;
    int child = 2;

    while (child <= h->heap_size)
    {
        if (child < h->heap_size && h->heap[child].key > h->heap[child + 1].key)
        {
            child++;
        }

        if (temp.key < h->heap[child].key)
            break;

        h->heap[parent] = h->heap[child];

        parent = child;
        child *= 2;
    }
    h->heap[parent] = temp;

    return item;
}

TreeNode* make_tree(TreeNode* left, TreeNode* right) {
    TreeNode* temp = (TreeNode*)malloc(sizeof(TreeNode));
    // 노드를 동적생성

    temp->left = left;
    temp->right = right;
    // 입력받은 노드 연결로 노드를 설정

    return temp;
}

int is_leaf(TreeNode* root) {
    return !(root->left) && !(root->right);
}

void print_code(TreeNode* root, int codes[], int top) {
    if (root->left) {
        codes[top] = 1;
        print_code(root->left, codes, top + 1);
    }
    if (root->right) {
        codes[top] = 0;
        print_code(root->right, codes, top + 1);
    }
    // 애네들로 재귀적으로 탐색해서 좌측 잎노드부터 판별하여 출력

    if (is_leaf(root)) { // 잎노드인가 판정
        printf("%c: ", root->ch);
        for (int i = 0; i < top; i++) {
            printf("%d", codes[i]);
        }
        printf("\n");
    }
}

void huffman_tree(int freq[], char ch_list[], int n) {
    TreeNode* node, * x; // 순서대로 weight, ch, left, right 로 구성
    element e, e1, e2; // 순서대로 ptree, ch, key로 구성되어있음, heap에 넣을 element 임시변수, 연산에 쓸거 2개

    HeapType* heap = create();
    init(heap);


    for (int i = 0; i < n; i++) {
        node = make_tree(NULL, NULL);
        // 노드 동적 생성, 각 요소들이 노드로 설정됨 (얘는 동적생성해서 노드를 만들어진 후 heap에 저장되어 관리되면서 연산중 변화함)
        e.ch = node->ch = ch_list[i];   // 노드와 힙 엘리먼트 설정
        e.key = node->weight = freq[i]; // 노드와 힙 엘리먼트 설정

        e.ptree = node; // 힙 엘리먼트의 ptree가 해당하는 허프만 노드를 가르키도록 설정
        insert_min_heap(heap, e); // 힙 인서트 (얘는 이미 배열 메모리 공간이 설정되어 있으므로 element를 매번 생성할 필요 없이 e를 수정해서 넣어두면 됨)
    }

    while (heap->heap_size > 1) { // 요소 하나만 들어있음 == 완성된 허프만트리의 루트만 들어있음
        // for (int i = 1; i < n; i++){ // 요소가 N개면 두 개를 뽑아 하나로 합치는 연산은 정확히 N - 1번 실행되어야 완료됨

            // 연산할 가장 빈도가 작은놈들을 e1, e2에 꺼내옴
        e1 = delete_min_heap(heap);
        e2 = delete_min_heap(heap);

        e.ptree = x = make_tree(e1.ptree, e2.ptree); // e1, e2가 연결된 새로운 허프만루트노드를 생성, element의 ptree에 설정
        e.key = x->weight = e1.key + e2.key; // element의 key를 e1, e2의 키값의 합으로 설정, 허프만트리의 weight도 해당 값으로 설정
        insert_min_heap(heap, e); // 힙에 새로 구성한 element(새로운 허프만 노드를 갖고있는 element)를 인서트
        // element와 node의 ch항목은 비어있음 (ch는 오직 잎노드만 갖고있는 정보)

        // printf("%d + %d = %d\n", e1.key, e2.key, e.key); 트리 생성 확인용
    }

    e = delete_min_heap(heap); // 

    // 허프만 코드 생성
    int codes[10]; // codes는 완성된 코드가 들어갈 공간
    int top = 0;
    print_code(e.ptree, codes, top);

}


int main()
{
    char ch_list[] = { 'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h'}; // 각 문자
    int freq[] = { 1, 1, 2, 3, 5, 8, 13, 21 }; // 문자당 빈도수

    huffman_tree(freq, ch_list, 8);

    return 0;
}
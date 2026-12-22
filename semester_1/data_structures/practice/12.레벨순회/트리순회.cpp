#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define TRUE 1
#define FLASE 0

// 트리노드 구조체 정의
typedef struct TreeNode {
    int data; // 데이터와
    struct TreeNode* left;  // 왼쪽 노드
    struct TreeNode* right; // 오른쪽 노드로 구성됨
    int is_thread; // 스레드를 활용하고 있는지 아닌지
}TreeNode;



// 임시로 직접 생성한 트리의 구조
///         n6
///     n2      n5
///  n1  NULL n3   n4


TreeNode n1 = { 1, NULL, NULL, 1 };
TreeNode n2 = { 2, &n1, NULL, 0};
TreeNode n3 = { 3, NULL, NULL, 1 };
TreeNode n4 = { 4, NULL, NULL, 0 };
TreeNode n5 = { 5, &n3, &n4, 0 };
TreeNode n6 = { 6, &n2, &n5, 0 };

// n6노드를 루트로 설정
TreeNode* root = &n6;

// 프리오더 (쭉쭉 내려가기)
void preorder(TreeNode* root) {
    if (root != NULL) {
        printf("%d ", root->data); // 일단 출력을 해 (이동하는 족족 그 노드를 출력)
        preorder(root->left);      // 일단 왼쪽을 싸아아아아악 돌아 (왼쪽이 없을때까지)                        
        preorder(root->right);     // 그 다음에 오른쪽이 있다면 오른쪽으로 이동해 (이후 왼쪽을 또 싸아악 돌게됨)
    }
}

// 포스트오더 (노드들을 싹 탐색하고 루트 탐색하기)
void postorder(TreeNode* root) {
    if (root != NULL) {
        postorder(root->left); // 일단 왼쪽을 싸아아아아악 돌아 (왼쪽이 없을때까지)
        postorder(root->right);// 그 다음에 오른쪽이 있다면 오른쪽으로 이동해 (이후 왼쪽을 또 싸아악 돌게됨)
        printf("%d ", root->data); // 그런 다음 출력을 해 (최하위 노드들)
    }
}

// 인오더
void inorder(TreeNode* root) {
    if (root != NULL) {
        inorder(root->left); // 일단 왼쪽으로 싸아아악 돌아! (왼쪽 없을때까지)
        printf("%d ", root->data); // 그 다음에 출력을 해! (탐색된 애들이 출력되겠지 (최하위의 좌측노드와 루트))
        inorder(root->right); // 오른쪽 있으면 오른쪽으로 내려가! (내려간 다음엔 다시 왼쪽을 탐색)
    }
}


// 수식트리 처리
int evaluate(TreeNode* root) {
    if (root == NULL) return 0;  // 만약 없는 노드라면 0을 리턴한다 (이게 계산의 시작이 되겠지)

    if (root->left == NULL && root->right == NULL) return root->data; // 단말노드라면 데이터 추출 (피연산자)

    else { // 비단말노드일시 (연산자일시)
        int op1 = evaluate(root->left); 
        int op2 = evaluate(root->right); // 각 좌우노드를 재귀로 호출하여 그쪽부터 계산하고, 계산이 끝났다면 해당값을 오퍼랜드로 받아옴
        printf("%d %c %d을 계산합니다.\n", op1, root->data, op2);
        switch (root->data) { // 해당 연산자 노드의 데이터(연산자) 추출하여 해당하는 연산 시행
            case '+': return op1 + op2;
            case '-': return op1 - op2;
            case '*': return op1 * op2;
            case '/': return op1 / op2;
        }
    }
    return 0;
}


// 디렉토리 용량 계산
int calc_dir_size(TreeNode* root) {
    int left_size, right_size;

    if (root == NULL) return 0; // 없는 노드라면 0을 리턴

    left_size = calc_dir_size(root->left);      // 왼쪽으로 향하는 노드들을 담당
    right_size = calc_dir_size(root->right);    // 오른쪽을 향하는 노드들을 담당

    return (root->data + left_size + right_size); // 해당하는 노드와 그 하위의 모든 값들을 더해 리턴
}


// 노드의 개수 계산 (마음으로 느껴, 얘는 특히 더 재귀재귀해서 직관으로 잘 안 보여)
int get_node_count(TreeNode* node) {
    int count = 0;

    if (node != NULL) // 노드가 있다면
        count = 1 + get_node_count(node->left) + get_node_count(node->right); // 카운트를 증가시키고, 왼쪽과 오른쪽의 노드를 센다(해당값도 카운트에 추가됨)
    return count;
}
// 이건 단말노드만 세는거
int get_leaf_count(TreeNode* node) {
    int count = 0;
    if (node != NULL) { // 있는 노드일때
        if (node->left == NULL && node->right == NULL) // 단말노드면 1리턴
            return 1;
        else // 비단말 노드라면 카운트값을 증가 (+1을 하지 않아 순수하게 리턴된 단말노드들만 계산됨)
            count = get_leaf_count(node->left) + get_leaf_count(node->right);
    }
    return count;
}

// 임시용 max함수
int max(int a, int b) { (a > b) ? a : b; }
// 트리의 높이 계산
int get_height(TreeNode* node) {
    int height = 0;
    if (node != NULL) // 있는 노드라면
        height = 1 + max( get_height(node->left), get_height(node->right) ); // 높이에 1을 더하고 좌,우측을 탐색하여 더 큰값을 높이에 추가
    return height;
}


TreeNode* find_successor(TreeNode* q) {
    TreeNode* p = q->right; // 받은 노드의 오른쪽 노드를 탐색 (노드를 따라가거나 스레드를 따라가게 됨)
    if (p == NULL || q->is_thread == TRUE) // 오른쪽에 노드가 없거나, 해당 노드가 스레드일 경우
        return p; // 그 오른쪽 노드를 리턴

    while (p->left != NULL) p = p->left; // 일단 맨 왼쪽 끝으로 보냄
    return p; // 그걸 다시 리턴 (아래 스레드 인오더에서 다시 이리로 보내질거임)
}

void thread_inoder(TreeNode* root) {
    TreeNode *q = root;

    while (q->left) q = q->left; // 일단 맨 왼쪽 끝으로 보냄

    do {
        printf("%d->", q->data);
        q = find_successor(q);
    } while (q); //q가 NULL일때까지 반복

}


// 메인
int main() {

    printf("전위순회: \n");
    preorder(root);
    printf("\n"); printf("\n");
    printf("후위순회\n");
    postorder(root);
    printf("\n"); printf("\n");
    printf("중위순회\n");
    inorder(root);

    // 스레드 연결
    n1.right = &n2;
    n3.right = &n3;

    thread_inoder(root);

    return 0;
}
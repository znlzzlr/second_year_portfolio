#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

typedef int element;
// 트리노드 구조체 정의
typedef struct TreeNode {
    element key; // 받는 데이터
    struct TreeNode* left;  // 왼쪽 노드
    struct TreeNode* right; // 오른쪽 노드로 구성됨
}TreeNode;

// 입력되는 예제 값: 
// 30 20 10 40 50 60 

// 노드 만드는 함수
TreeNode* new_node(element key) {
    // 노드 생성해서 값 설정
    TreeNode* temp = (TreeNode*)malloc(sizeof(TreeNode));
    temp->key = key;
    temp->left = temp->right = NULL;

    return temp;
}

TreeNode* search(TreeNode* node, element key);

// 노드 넣는 함수
TreeNode* insert_node(TreeNode* node, element key) {

    if (search(node, key) != NULL) {
        printf("중복된 노드입니다\n");
        return NULL;
    }

    if (node == NULL) return new_node(key); // 노드 만드는 함수(를 호출해서 리턴)

    if (key <= node->key) // 붙이려는 루트의 어디에 붙일지 결정
        node->left = insert_node(node->left, key); // 인서트 노드를 호출했으므로 템프(새 노드)가 리턴됨, 이후 루트의 해당하는 곳에 치환
    else
        node->right = insert_node(node->right, key); // 끝부분(NULL)이 나올때까지 각 방향에 맞게 쭉쭉 내려감

    return node;
    // 1. 루트가 노드를 잃지 않게 리턴해줌 (스택을 타고 위 노드로 돌아갈 때 루트에 노드를 다시 붙여줌)
    // (새 노드를 붙여 루트가 호출한 (스택의) insert_node로 복귀했을 때 저 return node;의 값이 node->left에 들어감)
    // (단말노드에 새 노드를 붙인 레벨의 경우, 새 노드가 붙은 이전단말노드를 리턴해 걔를 기존 루트에 다시 붙여줌)
    // 2. 완성된 트리를 main의 root의 제공해줌 (이건 부가적인 현상 겸 기능)
}


// 서치함수 (트리의 시작부분과 찾을 값을 파라미터로 받음)
TreeNode* search(TreeNode* node, element key) {
    // 아예 찾는 노드가 없을 시 NULL 리턴
    if (node == NULL) return node;

    // 탐색 성공시 리턴    
    if (node->key == key) return node;
    else if (key < node->key) // 좌측 탐색
        return search(node->left, key); // 리턴이 반드시 필요함 (맨 아래에서 리턴된 값을 그대로 받아서 그대로 리턴함 (위로 쭉쭉 올려보냄))
    else                      // 우측 탐색
        return search(node->right, key);
}


// 삭제 함수 용 맨 왼쪽 단말노드를 찾는 함수
TreeNode* min_value_node(TreeNode* node) {
    TreeNode* current = node;

    // 맨 왼쪽 노드를 탐색 (우측 서브트리의 가장 작은 값)
    while (current->left != NULL)
        current = current->left;

    return current;
}

// 삭제함수
TreeNode* delete_node(TreeNode* root, int key) {
    if (root == NULL) return root;

    // 만약 키가 루트보다 작으면 왼쪽 서브 트리에 있는 것임
    if (key < root->key) {
        root->left = delete_node(root->left, key);
    }
    // 만약 키가 루트보다 크면 오른쪽 서브 트리에 있는 것임
    else if (key > root->key) {
        root->right = delete_node(root->right, key);
    }

    // 키가 루트와 같으면 이 노드를 삭제
    else {
        // 두 자식 중 하나라도 비어있는 경우 그 노드를 제거하고 자식들을 기존 부모에 붙임
        if (root->left == NULL) {
            TreeNode* temp = root->right;
            free(root);
            return temp;
        }
        else if (root->right == NULL) {
            TreeNode* temp = root->left;
            free(root);
            return temp;
        }
        // 만약 자식이 둘 다 있다면 우측 서브트리의 가장 작은값을 탐색한다
        TreeNode* temp = min_value_node(root->right);

        // 삭제할 노드를 탐색할 노드로 대체
        root->key = temp->key;
        // 대체한 그 노드를 삭제
        root->right = delete_node(root->right, temp->key);
    }
    return root;
}

// 프리오더 (쭉쭉 내려가기)
void preorder(TreeNode* root) {
    if (root != NULL) {
        printf("%d ", root->key); // 일단 출력을 해 (이동하는 족족 그 노드를 출력)
        preorder(root->left);      // 일단 왼쪽을 싸아아아아악 돌아 (왼쪽이 없을때까지)                        
        preorder(root->right);     // 그 다음에 오른쪽이 있다면 오른쪽으로 이동해 (이후 왼쪽을 또 싸아악 돌게됨)
    }
}

// 포스트오더 (노드들을 싹 탐색하고 루트 탐색하기)
void postorder(TreeNode* root) {
    if (root != NULL) {
        postorder(root->left); // 일단 왼쪽을 싸아아아아악 돌아 (왼쪽이 없을때까지)
        postorder(root->right);// 그 다음에 오른쪽이 있다면 오른쪽으로 이동해 (이후 왼쪽을 또 싸아악 돌게됨)
        printf("%d ", root->key); // 그런 다음 출력을 해 (최하위 노드들)
    }
}

// 인오더
void inorder(TreeNode* root) {
    if (root != NULL) {
        inorder(root->left); // 일단 왼쪽으로 싸아아악 돌아! (왼쪽 없을때까지)
        printf("%d ", root->key); // 그 다음에 출력을 해! (탐색된 애들이 출력되겠지 (최하위의 좌측노드와 루트))
        inorder(root->right); // 오른쪽 있으면 오른쪽으로 내려가! (내려간 다음엔 다시 왼쪽을 탐색)
    }
}

// 노드의 개수 계산
int get_node_count(TreeNode* node) {
    int count = 0;

    if (node != NULL) // 노드가 있다면
        count = 1 + get_node_count(node->left) + get_node_count(node->right); // 카운트를 증가시키고, 왼쪽과 오른쪽의 노드를 센다(해당값도 카운트에 추가됨)
    return count;
}

// 단말노드 개수 계산
int get_leafnode_count(TreeNode* node) {
    int count = 0;

    if (node == NULL)
        return 0;

    if ((node->left != NULL || node->right != NULL)) // 노드가 있다면
        count = get_leafnode_count(node->left) + get_leafnode_count(node->right); // 카운트를 증가시키고, 왼쪽과 오른쪽의 노드를 센다(해당값도 카운트에 추가됨)
    else
        return 1;
    return count;
}

// max함수
int max1(int a, int b) { return (a > b) ? a : b; }
// 트리의 높이 계산
int get_height(TreeNode* node) {
    int height = 0;
    if (node != NULL) // 있는 노드라면
        height = 1 + max1(get_height(node->left), get_height(node->right)); // 높이에 1을 더하고 좌,우측을 탐색하여 더 큰값을 높이에 추가
    return height;
}

void print_tree(TreeNode* root, int space) {
    if (root == NULL) {
        for (int i = 0; i < space; i++) {
            printf(" ");
        }
        printf("N");
        return;
    }

    // 호출마다 증가시키자
    space += 5;

    // 오른쪽 맨 끝 자식 노드를 먼저
    print_tree(root->right, space);

    // 현재 노드 출력
    printf("\n"); // 한칸 내려가서 (루트로 이동하거나, 좌측노드로 이동하는 모양)
    for (int i = 5; i < space; i++) {
        printf(" "); 
    }
    printf("%d\n", root->key);

    // 그 다음에 왼쪽놈들
    print_tree(root->left, space);
}

// 메뉴
void menu(TreeNode* root) {
    int input = 1;
    int key;
    int gaesu;

    TreeNode* temp = root;

    while (input != 0) {
        printf("사용할 기능을 선택하시오\n");
        printf("0. 프로그램 종료\n1. 노드 삽입\n2. 노드 삭제\n3. 노드 검색\n4. 중위순회\n5. 트리의 총 노드 수\n6. 트리의 단말노드의 수\n7. 트리의 높이\n8. 트리의 모양\n");


        scanf("%d", &input);

        switch (input) {
        case 0: 
            printf("프로그램을 종료합니다\n");
            Sleep(500); break;

        case 1:
            printf("추가할 노드 값을 입력하시오: ");
            scanf("%d", &key);
            printf("."); Sleep(700); printf("."); Sleep(700); printf("."); Sleep(700); printf("\n");
            if (root == NULL) {root = insert_node(root, key);} // 최초 예외처리
            else { temp = insert_node(root, key); }
            if(temp != NULL) printf("%d노드를 추가했습니다\n", key); // 중복처리
            printf("--------------------\n\n");
            Sleep(500); break;

        case 2: // dk 없는 노드 삭제는 못 감지하네 쩝
                // 걍 여기서 감지하면 되잖아 바보네
            printf("삭제할 노드 값을 입력하시오: ");
            scanf("%d", &key);
            printf("."); Sleep(700); printf("."); Sleep(700); printf("."); Sleep(700); printf("\n");
            if (search(root, key) == NULL) {
                printf("%d 노드는 존재하지 않는 노드입니다\n", key);
            }
            else {
                printf("%d노드를 삭제했습니다\n", key);
                root = delete_node(root, key);
            }
            printf("--------------------\n\n");
            Sleep(500); break;

        case 3:
            printf("검색 노드 값을 입력하시오: ");
            scanf("%d", &key);

            if (search(root, key) != NULL) {
                printf("."); Sleep(700); printf("."); Sleep(700); printf("."); Sleep(700); printf("\n");
                printf("%d노드가 존재합니다\n", key);
            }
            else {
                printf("."); Sleep(700); printf("."); Sleep(700); printf("."); Sleep(700); printf("\n");
                printf("노드가 존재하지 않습니다\n");
            }
            printf("--------------------\n\n");
            Sleep(500); break;

        case 4:
            printf("중위순회를 실행합니다\n");
            printf("."); Sleep(700); printf("."); Sleep(700); printf("."); Sleep(700); printf("\n");
            inorder(root);
            printf("\n--------------------\n\n");
            Sleep(500); break;

        case 5:
            printf("트리의 노드 개수를 계산합니다\n");
            gaesu = get_node_count(root);
            printf("."); Sleep(700); printf("."); Sleep(700); printf("."); Sleep(700); printf("\n");
            printf("트리의 총 노드 개수: %d\n", gaesu);
            printf("--------------------\n\n");
            Sleep(500); break;

        case 6:
            printf("트리의 잎노드 개수를 계산합니다\n");
            gaesu = get_leafnode_count(root);
            printf("."); Sleep(700); printf("."); Sleep(700); printf("."); Sleep(700); printf("\n");
            printf("트리의 총 잎노드 개수: %d\n", gaesu);
            printf("--------------------\n\n");
            Sleep(500); break;

        case 7:
            printf("트리의 높이를 계산합니다\n");
            gaesu = get_height(root);
            printf("."); Sleep(700); printf("."); Sleep(700); printf("."); Sleep(700); printf("\n");
            printf("트리의 높이: %d\n", gaesu);
            printf("--------------------\n\n");
            Sleep(500); break;
            
        case 8:
            printf("트리를 출력합니다\n");
            printf("."); Sleep(700); printf("."); Sleep(700); printf("."); Sleep(700); printf("\n");
            print_tree(root, 0);
            printf("\n--------------------\n\n");
            Sleep(500); break;

        default:
            printf("잘못된 입력입니다\n");
            printf("--------------------\n\n");
            Sleep(500); break;

        }
    }
}

int main() {

    TreeNode* root = NULL;

    // menu(root);

    root = insert_node(root, 30);
    root = insert_node(root, 20);
    root = insert_node(root, 10);
    root = insert_node(root, 40);
    root = insert_node(root, 50);
    root = insert_node(root, 60);

    menu(root);

    return 0;
}
#include <stdio.h>
#include <stdlib.h>
#define MAX_VERTICES 4

// 그래프 노드 (리스트 노드) 구조체
typedef struct GraphNode {
    int vertex; // 정점 번호
    struct GraphNode* link; // 링크, 자기참조구조체
}GraphNode;

// 그래프타입 구조체
typedef struct GraphType {
    int n; // 정점의 개수
    GraphNode* adj_list[MAX_VERTICES]; // 리스트의 처음 시작들을 담는 배열 (해당 배열이 각 정점의 출발들을 담고있음)
}GraphType;

// 초기화함수
void init(GraphType* g) {
    // 정점개수 초기화
    g->n = 0;

    // 배열 전체 초기화
    for (int i = 0; i < MAX_VERTICES; i++) {
        g->adj_list[i] = NULL; // 모든 정점들의 시작을 NULL로 초기화
    }
}

// 정점 삽입 함수
void insert_vertex(GraphType* g, int v) {
    if (g->n >= MAX_VERTICES) {
        printf("현재 최대 정점입니다");
        return;
    }
    g->n++; // 그냥 n만 늘려요
}

// 간선 삽입 함수 (그래프, 선택한 정점 넘버, 연결할 정점 넘버)
void insert_edge(GraphType* g, int u, int v) {
    // 예외처리
    if (u >= g->n || v >= g->n || u < 0 || v < 0) {
        printf("error: 미존재 정점 선택 (%d, %d)\n", u, v);
        return;
    }

    GraphNode* node = (GraphNode*)malloc(sizeof(GraphNode)); // 노드 생성 (해당 노드가 곧 연결된 정점을 표현)
    node->vertex = v; // 연결되는 정점의 번호
    node->link = g->adj_list[u]; 
    // 최초는 NULL, 이후에는 가장 배열에 가장 가까이 붙어있는 리스트
    // 즉 가장 최근에 생성된 애를 이번에 생성되는 애 링크로 붙이겠다

    g->adj_list[u] = node; // 이후 가장 쌔삥인 놈을 배열에 연결

}

// DFS (재귀)
int visited[MAX_VERTICES];
void init_visited() {
    for (int i = 0; i < MAX_VERTICES; i++)
        visited[i] = 0;
}

void dfs_adj_list(GraphType* g, int v) {
    GraphNode* w;
    visited[v] = 1;

    printf("[%d]", v); // 방문한 정점의 번호를 출력

    for (w = g->adj_list[v]; w ; w = w->link) {
        // w가 배열의 시작부에서 출발해서, 링크노드들을 순회 (끝부분인 NULL에 도달할 때 까지)

        if (!visited[w->vertex]) { 
            // 간선이 있는 애들로만 구성되어있어서 행렬과 달리 간선 판별 조건이 필요없음
            // 그러므로 방문 여부만 확인
            printf("->");
            dfs_adj_list(g, w->vertex); // 한 단계 깊게 들어가 탐색 (현재 탐색하는 링크(정점)에 해당하는 배열로 이동
        }
    }
}

// 출력함수
void printgraph(GraphType* g) {
    int size = g->n;
    GraphNode* temp;

    for (int i = 0; i < size; i++) {
        temp = g->adj_list[i];
        printf("정점 [%02d]의 인접 리스트: ", i);

        while (temp != NULL) {
            printf("->[%d]", temp->vertex);
            temp = temp->link;
        }
        printf("\n");
    }
}

int main() {
    GraphType* g = (GraphType*)malloc(sizeof(GraphType)); // 그래프 타입 동적할당
    init(g);

    for (int i = 0; i < MAX_VERTICES; i++) {
        insert_vertex(g, i);
    }

    insert_edge(g, 0, 1); insert_edge(g, 1, 0); // 행렬마냥 함수에서 양방향하는게 쉽지않아서 양방향 따로따로
    insert_edge(g, 0, 2); insert_edge(g, 2, 0);
    insert_edge(g, 0, 3); insert_edge(g, 3, 0);
    insert_edge(g, 1, 2); insert_edge(g, 2, 1);
    insert_edge(g, 2, 3); insert_edge(g, 3, 2);

    // 출력
    printgraph(g);

    // DFS
    printf("DFS:");
    dfs_adj_list(g, 0);
    init_visited();
    printf("\n");


    return 0;
}
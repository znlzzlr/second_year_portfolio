#include <stdio.h>
#include <stdlib.h>

#define MAX_VERTICES 7
#define INF 1000L // 무한대를 의미 (longtype이라는 뜻의 L)

int parent[MAX_VERTICES]; // 부모노드 배열 (부모 노드가 몇 번 정점(인덱스)인지를 저장함(-1이면 최상위 노드))

void set_init(int n) {
    for (int i = 0; i < n; i++) {
        parent[i] = -1; // 부모노드 배열 초기화
    }
}

struct Edge { // 연결된 간선의 정보를 담을 구조체 (이후 배열에 담아 관리함)
    int start, end, weight; // 연결할 간선의 시작, 끝, 가중치
};

typedef struct GraphType {
    // 간선의 수
    int e; 

    // 구조체 간선 배열 (간선들의 정보를 담음)(책에서는 2 * MAX_VERTICES로 되어있음)(실제에서는 보통 간선의 개수를 입력받거나 읽어들여 그에 맞춰 동적할당을 진행함)
    struct Edge edges[MAX_VERTICES * (MAX_VERTICES - 1) / 2];
}GraphType;

// 간선 개수와 배열을 초기화
void graph_init(GraphType* g) {
    g->e = 0; // 최초 간선개수 0개

    // 간선배열 초기화
    for (int i = 0; i < 2 * MAX_VERTICES; i++) {
        g->edges[i].start = 0;
        g->edges[i].end = 0;
        g->edges[i].weight = INF;
    }
}

void insert_edge(GraphType* g, int start, int end, int weight) {
    // 순서대로 간선 정보를 채움
    g->edges[g->e].start = start;
    g->edges[g->e].end = end;
    g->edges[g->e].weight = weight;

    // 간선도 하나 늘었죠
    g->e++;
}

int compare(const void* a, const void* b) { // 정렬할 대상의 타입을 모르기 때문에 void 로 받음
    struct Edge* x = (struct Edge*)a; // a로 받은 정렬할 대상을 알맞은 타입인 Edge으로 변환
    struct Edge* y = (struct Edge*)b;

    // 리턴값은 -1 or 0 or 1 (각각 유지, 동일, 스왑)
    return (x->weight - y->weight);
}

// 부모를 찾는 함수
int set_find(int curr) {
    while (parent[curr] != -1) {
        curr = parent[curr]; // 현재 하위가 가르키는 노드로 거슬러 올라가 머리를 찾음
    }

    return curr; // 머리 번호를 리턴
}

/* 수업에서는 이렇게 재귀의 방식으로 처리
int set_find(int curr){
    if (parent[curr] == -1) return curr;
    return set_find(parent[curr]);
}
*/

// 정점을 2개 선택하여 집합이 다르다면 연결 (내 코드에서는 중복기능이여서 선언만하고 사용 X)
void set_union(int start, int end) {
    int root1 = set_find(start);
    int root2 = set_find(end);

    if (root1 != root2) { // 속한 집합이 다르다면
        parent[root1] = root2; // 스타트 배열의 값이 엔드 배열이 됨 (즉 스타트의 부모로 엔드가 설정) 
    }
}

void kruskal(GraphType* g) {
    int edge_accepted = 0; // MST 간선 개수 = 정점의 개수-1 에 활용할 변수
    int uset, vset; // 각 정점 집합의 최상위 노드를 담을 변수
    struct Edge e;  // edges 배열의 맨 위 값을 임시로 담을 구조체

    set_init(MAX_VERTICES); // parent 배열을 초기화

    // 가중치에서 오름차순으로 간선 정보들을 정렬
    qsort(g->edges, g->e, sizeof(struct Edge), compare); // 배열, 배열크기, 배열 1칸의 용량, 정렬 방식을 지정하는 함수


    // Kruskal
    int i = 0;
    while (edge_accepted < MAX_VERTICES - 1) { // 간선 선택 횟수는 정점의 수-1
        e = g->edges[i]; // 현재 가장 작은 가중치의 간선을 선택

        // 선택된 각 정점의 부모노드(집합을) 탐색
        uset = set_find(e.start);
        vset = set_find(e.end);
        if (uset != vset) { // 최상위 집합이 다르면
            printf("간선 (%d, %d): %d\n", e.start, e.end, e.weight);

            edge_accepted++; // 간선이 하나 생겼으니 실행횟수 증가 

            parent[uset] = vset; // 얘가 union함수를 대체하고있음
            // set_union(uset, vset); // 안전한 parent 배열 갱신을 위한 모듈화
        }
        i++; // 간선이 선택되던, 선택되지 않던 다음 간선을 탐색
    }
    // 마지막 parent 배열 출력
    for (int i = 0; i < MAX_VERTICES; i++) {
        printf("[%d]", parent[i]);
    }printf("\n");
}

// main
int main() {
    GraphType* g; // 간선 배열과 간선의 수를 저장함
    g = (GraphType*)malloc(sizeof(GraphType));
    graph_init(g); // 각 간선의 배열들을 0, 0, INF 으로 초기화 (연결된 것이 현재 하나도 없으며, 각 정점간 이동의 비용이 무한대이다)

    // 그래프의 간선을 연결 (간선배열, 출발, 끝, 가중치 (무방향이지만 부모노드(트리)를 구성해야하므로 방향 그래프처럼 연결해야함))
    insert_edge(g, 0, 1, 29); 
    insert_edge(g, 1, 2, 16);
    insert_edge(g, 2, 3, 12);
    insert_edge(g, 3, 4, 22);
    insert_edge(g, 4, 5, 27);
    insert_edge(g, 5, 0, 10);
    insert_edge(g, 6, 1, 15);
    insert_edge(g, 6, 3, 18);
    insert_edge(g, 6, 4, 25);

    // 크루스칼 알고리즘 실행
    kruskal(g);

    free(g);

}
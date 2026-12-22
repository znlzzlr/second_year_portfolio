#include <stdio.h>
#include <stdlib.h>

#define MAX_VERTICES 6 // 정점 개수

////////////////////////////// 큐
#define MAX_QUEUE_SIZE 10

typedef int element;
typedef struct { // 큐 타입
    element  queue[MAX_QUEUE_SIZE];
    int  front, rear;
} QueueType;

// 오류 함수
void error(const char* message) {
    fprintf(stderr, "%s\n", message);
    exit(1);
}

// 공백 상태 검출 함수
void queue_init(QueueType* q) {
    q->front = q->rear = 0;
}

// 공백 상태 검출 함수
int is_empty(QueueType* q) {
    return (q->front == q->rear);
}

// 포화 상태 검출 함수
int is_full(QueueType* q) {
    return ((q->rear + 1) % MAX_QUEUE_SIZE == q->front);
}

// 삽입 함수
void enqueue(QueueType* q, element item) {
    if (is_full(q))
        error("큐가 포화상태입니다");
    q->rear = (q->rear + 1) % MAX_QUEUE_SIZE;
    q->queue[q->rear] = item;
}

// 삭제 함수
element dequeue(QueueType* q) {
    if (is_empty(q))
        error("큐가 공백상태입니다");
    q->front = (q->front + 1) % MAX_QUEUE_SIZE;
    return q->queue[q->front];
}
//////////////////////////////

// 행렬로 그래프 저장
// 2차원 배열이여도 메모리에는 선형적으로 저장되므로 각 행의 주소차이는 16바이트임
typedef struct {
    int n; // 정점의 수
    int adj_mat[MAX_VERTICES][MAX_VERTICES]; // 인접행렬 (그래프)
}GraphType;

// 초기화 함수
void init(GraphType* g) {
    g->n = 0; // 최초 정점은 0개

    for (int r = 0; r < MAX_VERTICES; r++) {
        for (int c = 0; c < MAX_VERTICES; c++) {
            g->adj_mat[r][c] = 0;
        }
    } // 최초 간선들은 모두 0
}

// 출력 함수
void print_adj_mat(GraphType* g) {
    for (int r = 0; r < MAX_VERTICES; r++) {
        for (int c = 0; c < MAX_VERTICES; c++) {
            printf("[%d]", g->adj_mat[r][c]);
        }
        printf("\n");
    }
}

// 정점 생성 함수
void insert_vertex(GraphType* g, int v) {
    // 예외처리 구문
    if ((g->n) >= MAX_VERTICES) {
        printf("정점의 수 초과\n");
        return;
    }

    g->n++; // 그냥 정점 하나 늘었다~ (실제 메모리는 main에서 동적할당되며, 배열에서 활용되므로)
}

// 간선 연결 함수
void insert_edge(GraphType* g, int start, int end) { 
    // 예외처리
    if (start >= g->n || end >= g->n || start < 0 || end < 0) {
        printf("error: 미존재 정점 선택\n");
        return;
    }

    g->adj_mat[start][end] = 1;
    // g->adj_mat[end][start] = 1;
    // 배열을 수정해 간선 연결, 전치 형태도 1이 됨
}

// visited 배열
int visited[MAX_VERTICES]; // 함수 외부에서 선언한 int 배열은 자동으로 0으로 초기화
// visited 배열 초기화 함수
void init_visited() {
    for (int i = 0; i < MAX_VERTICES; i++)
        visited[i] = 0;
}

// 깊이 우선 탐색 함수
void dfs_mat(GraphType* g, int v) {
    visited[v] = 1; // 해당 정점에서 탐색을 진행한다 == 현재 정점은 이미 방문한 상태가 된다
    printf("정점[%d]", v); // 0번 정점을 출력해야하므로 for문 외부에서 실행 (어차피 포문내부 조건이 맞으면 재귀로 실행되므로)

    for (int w = 0; w < g->n; w++) { // 정점 개수만큼 반복
        if ((g->adj_mat[v][w]) && !visited[w]) { // 만약 간선이 있고, 방문하지 않은 정점이라면
            printf("->");
            dfs_mat(g, w); // 재귀호출 
            // 현재 탐색하는 열 정보(가 1일경우)에 
            // 그 번호의 행으로 이동하여 탐색을 진행해야하므로
            // 현재 탐색중인 열 정보, 즉 w가 파라미터로 들어감
        }
        // 재귀 탈출시 여기로 복귀하여 반복문 실행
    }
}

// 너비 우선 탐색 함수 (큐 사용)
void bfs_mat(GraphType* g, int v) {
    visited[v] = 1; // 시작하는 정점 visited
    printf("정점[%d]", v);
    QueueType q;
    queue_init(&q);
    enqueue(&q, v); // 시작점 큐에 넣어서 루프(탐색) 시작


    while (!is_empty(&q)) { // 큐에 무언가 들어있는 동안
        v = dequeue(&q); // 노드 하나 전부 탐색했으면 큐에서 다음 탐색할 노드 꺼내오기
        // 디큐하는 행동이 탐색할 행을 결정하는 행임

        for (int i = 0; i < g->n; i++) { // 선택된 정점의 모든 간선을 탐색할거임 (선택된 행의 열들을 탐색)
            if (g->adj_mat[v][i] && !visited[i]) { // 간선이 존재하고, 방문 기록이 없으면

                printf("->정점[%d]", i);
                enqueue(&q, i);
                visited[i] = 1;
                // 정점 출력, 인큐, 방문기록
            }
        }
    }
}


int main() {
    GraphType* g;
    g = (GraphType*)malloc(sizeof(GraphType));
    init(g);

    for (int i = 0; i < MAX_VERTICES; i++) {
        insert_vertex(g, i); // 0 ~ (MAX_VERTICES-1) 번 정점 생성
    }

    // 방향 그래프
    insert_edge(g, 0, 2);
    insert_edge(g, 0, 4);
    insert_edge(g, 2, 3);
    insert_edge(g, 2, 1);
    insert_edge(g, 1, 5);
    insert_edge(g, 4, 5);
    
    // 그래프 배열 출력
    printf("Graph matrix:\n");
    print_adj_mat(g);
    printf("\n");

    // DFS
    printf("DFS:");
    dfs_mat(g, 0); // 0에서 스타트
    init_visited();
    printf("\n");

    // BFS
    printf("BFS:");
    bfs_mat(g, 0);
    init_visited();
    printf("\n");


    free(g);

    return 0;
}
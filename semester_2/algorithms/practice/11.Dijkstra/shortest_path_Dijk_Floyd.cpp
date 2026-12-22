#include <stdio.h>
#include <stdlib.h>

// 상수 설정
#define TRUE 1
#define FALSE 0
#define INF 1000
#define INT_MAX 10000000 // 최소값 비교를 위한 시드값

#define MAX_VERTICES 7

// 그래프 구조체
typedef struct GrapeType
{
    int n; // 정점의 수
    int weight[MAX_VERTICES][MAX_VERTICES]; // 비용행렬
}GrapeType;

// Distance 상태 출력함수
void print_status(GrapeType* g, int* distance) {
    for (int i = 0; i < g->n; i++) {
        if (distance[i] == INF)
            printf("[INF]");
        else
            printf("[%3d]", distance[i]);
    }printf("\n");
}

// Floyd weight 배열 출력 함수
void print_floyd(GrapeType* fg) {
    printf("최종 weight 배열:\n");
    for (int i = 0; i < fg->n; i++) {
        for (int j = 0; j < fg->n; j++) {
            if (fg->weight[i][j] == INF)
                printf("[INF]");
            else
                printf("[%3d]", fg->weight[i][j]);
        }printf("\n"); // 줄바꿈
    }
}

// 최단거리 정점 리턴하는 함수 (현재 정점에서 갈 수 있는 정점들의 가중치를 비교함)
int choose(int* distance, int n, int* found) { // found는 selected와 유사한 역할 (이미 집합에 소속되었는지 확인)
    int min, minpos; // 최소가중치와, 그 가중치에 해당하는 정점
    
    min = INT_MAX; // 정수형에서 제일 큰 값 (INT_MAX 하면 된다는데 왜 안되지 걍 define함)
    minpos = -1; // 초기 선택노드 (유효한 정점이 없다면 -1맅턴)

    // 비교
    for (int i = 0; i < n; i++) {
        if (!found[i]) {
            if (min > distance[i]) {
                min = distance[i]; // 가중치 값이 더 작은 정점이 있으면
                minpos = i; // 그 정점으로 리턴값을 변경
            }
        }
    }

    return minpos; // 가중치가 최소인 정점의 넘버 리턴
}

// Dijkstra
void Dijkstra(GrapeType* g, int start, int* distance, int* found) {
    // 초기 세팅 (0번정점 선택)
    for (int i = 0; i < g->n; i++) {
        distance[i] = g->weight[start][i]; // 디스턴스 초기 세팅 (0번 정점에서 갈 수 있는 가중치 정보로 Distance를 세팅)
        found[i] = FALSE;                  // 얘도 초기화
    }

    found[start] = TRUE; // 방문한 놈을 체크 (0번 정점)
    distance[start] = 0; // 본인에게는 거리가 0 
    // (근데 이건 저 위에서 weight 넣을 때 들어가고, 해당 코드는 일종의 안전장치, 코드 가독성과 의도 강조의 역할)


    // Dijkstra
    int u; // 최단거리 이동가능 정점을 담을 변수

    for (int i = 0; i < g->n - 1; i++) {
        print_status(g, distance); // 매 정점 선택마다 Distance의 상태를 출력

        u = choose(distance, g->n, found); // u에 집합에 편입시킬 정점넘버를 대입
        if (u == -1) break; // 더 이상 갈 수 있는 정점이 없으면 강제탈출
        found[u] = TRUE; // u 번호 정점을 S집합에 편입

        // Distance remake
        for (int w = 0; w < g->n; w++) {
            if (!found[w]) { // 현재 탐색하는 정점이 S집합 외부의 정점일 경우
                if (distance[w] > distance[u] + g->weight[u][w]) { // 현재 w번 정점 이동최소값이 
                    distance[w] = distance[u] + g->weight[u][w];   // 선택된 정점 u를 거쳐서 w번 정점으로 이동하는 값보다 작으면 디스턴스 갱신
                                                                   // (start -> w ||| start -> u -> w)
                }
            }
        } // end for (Distance)
    } // end for (Dijkstra)

    printf("\n최종 distance(시작 정점: %d):\n", start);
    print_status(g, distance);
}

// Floyd
void Floyd(GrapeType g) {
    GrapeType fg = g; // Floyd Grapetype을 선언하여 복사 (weight 전체를 수정해야하므로)

    for (int k = 0; k < fg.n; k++) 
        for (int i = 0; i < fg.n; i++) 
            for (int j = 0; j < fg.n; j++) 
                if (fg.weight[i][j] > fg.weight[i][k] + fg.weight[k][j])
                    fg.weight[i][j] = fg.weight[i][k] + fg.weight[k][j];

    print_floyd(&fg);
}

// main
int main() {
    // 교재에서는 전역변수로 썼는데 난 싫어서 걍 메인에서 만들어서 매개변수로 보냄
    int distance[MAX_VERTICES]; // 최단거리 완성용 배열
    int found[MAX_VERTICES];  // 방문여부 저장용 배열

    GrapeType g = { // 정점개수랑 weight배열 채우기
        7,
        {
            {  0,   7, INF, INF,   3,  10, INF},

            {  7,   0,   4,  10,   2,   6, INF},

            {INF,   4,   0,   2, INF, INF, INF},

            {INF,  10,   2,   0,  11,   9,   4},

            {  3,   2, INF,  11,   0, INF,   5},

            { 10,   6, INF,   9, INF,   0, INF},

            {INF, INF, INF,   4,   5, INF,   0},
        }
    };

    Dijkstra(&g, 0, distance, found);
    Floyd(g);

    return 0;
}
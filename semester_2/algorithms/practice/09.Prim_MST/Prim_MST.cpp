#include <stdio.h>
#include <stdlib.h>

#define TRUE 1
#define FALSE 0
#define INF 1000L // 무한대를 의미 (longtype이라는 뜻의 L)

#define MAX_VERTICES 7

typedef struct GraphType {
    int n; // 정점의 수
    int weight[MAX_VERTICES][MAX_VERTICES]; // 비용행렬
}GraphType;

// 가장 작은 디스턴스를 갖는 정점 넘버를 리턴 (거대한 정점을 기준 또한 이걸로 가장 싼 간선을 선택할 수 있다)
int get_min_vertex(int n, int* selected, int* distance) {
    int v; // 방문하지 않은 정점을 담을 변수

    // 방문하지 않은 최초 변수 찾기 
    // (아래 반복문에서는 최초값이 없으면 디스턴스 비교가 불가능하므로 이러한 방식을 사용)
    // (걍 아래 for에 조건 추가하는게 더 깔끔하지 않나)
    // 가짜 무한대인 INF에 의해 발생하는 문제들을 방지할 수 있는 방식 (근데 이미 INF잔뜩 써놓고선 ㅋㅋㅋㅋ)
    for (int i = 0; i < n; i++) {
        if (!selected[i]) { // 방문 여부 검출
            v = i; // 아직 방문하지 않은 노드 하나를 기준으로 잡음
            break;
        }
    }

    for (int i = 0; i < n; i++) {
        if (!selected[i] && (distance[i] < distance[v])) { // 디스턴스 배열에서 더 짧은 거리가 있다면
            v = i; // v를 갱신
        }
    }
    return v; // 가장 싼 거리의 정점 리턴
}

// prim
void prim(GraphType* g, int s) {
    int selected[MAX_VERTICES]; // 방문한 정점인가?
    int distance[MAX_VERTICES]; // 가중치가 얼마인가?
    int u; // 새로 방문하게될 정점


    for (int i = 0; i < g->n; i++) {
        distance[i] = INF;   // 디스턴스 배열 초기화
        selected[i] = FALSE; // 방문여부 초기화
    }
    distance[s] = 0; // 초기 시작인 자기 자신노드의 가격을 설정, 이동비용은 0이라는 의미


    // prim for
    for (int i = 0; i < g->n; i++) { // (노드의 개수)-1 번 반복
        u = get_min_vertex(g->n, selected, distance); // 방문한적 없는 가장 낮은 디스턴스의 노드넘버를 리턴 (전체 정점을 탐색하여 (방문한적 없는) 가장 싼 간선을 선택

        selected[u] = TRUE; // 방문한 노드는 다시 방문을 고려하지 않을 것임
        printf("정점 %d 추가\n", u);

        // 디스턴스 배열을 갱신
        // 디스턴스가 현재 방문된 노드들에서 다른 노드로 진행할 수 있는 가장 낮은 간선값들을 가지고 있음
        // 따라서 새로 추가된 노드에서 기존 디스턴스보다 더 작은 거리를 가지는지 체크함
        // 이렇게하면 다른 노드로 진행하는 새로운 간선과
        // 다른 노드로 진행하는 더 낮은 간선값을 디스턴스가 갖게 됨

        for (int v = 0; v < g->n; v++) { // 새로이 추가된 노드행(행렬)을 탐색
            if (g->weight[u][v] != INF) { // 새로이 추가된 노드에서 연결 안 된(INF) 간선들은 무시
                if (!selected[v] && (g->weight[u][v] < distance[v])) {
                    // 방문한적 있는 노드들은 거리를 고려할 필요가 없음 (다시 갈일 없으니까)
                    // 새로이 추가된 노드에서 뻗은 간선이 기존의 루트보다 저렴할 경우
                    distance[v] = g->weight[u][v]; // 해당 노드로 향하는 디스턴스를 갱신
                }
            }
        } // end distance for


        /* 디스턴스 출력
        printf("distance: ");
        for (int i = 0; i < g->n; i++){
            if (distance[i] == INF)
                printf("[INF]");
            else
                printf("[%03d]", distance[i]);
        }
        printf("---\n");
        */

    } // end prim for

}


int main() {

    GraphType g = {
        7, // 노드 개수(n)
        {
            { 0 ,  29, INF, INF, INF,  10, INF},

            { 29,  0 ,  16, INF, INF, INF,  15},

            {INF,  16,  0 ,  12, INF, INF, INF},

            {INF, INF,  12,  0 ,  22, INF,  18},

            {INF, INF, INF,  22,  0 ,  27,  25},

            { 10, INF, INF, INF,  27,  0 , INF},

            {INF,  15, INF,  18,  25,  INF, 0 }
        } // 비용행렬
    };

    prim(&g, 0);

    return 0;
}
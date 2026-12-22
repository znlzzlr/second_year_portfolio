#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <cstdlib>
#include <windows.h>
#include <conio.h>

// 상수 설정
#define TRUE 1
#define FALSE 0
#define INF 1000
#define INT_MAX 10000000 // 최소값 비교를 위한 시드값

#define MAX_VERTICES 7

// 그래프 구조체
typedef struct GraphType
{
    int n; // 정점의 수
    int weight[MAX_VERTICES][MAX_VERTICES]; // 비용행렬
}GraphType;



// 크루스카아ㅏㅏㅏㅏㅏㅏㅏㅏㅏㅏㅏㅏㅏㅏㅏㅏㅏㅏㅏㅏㅏㅏㅏ

int parent[MAX_VERTICES]; // 부모노드 배열 (부모 노드가 몇 번 정점(인덱스)인지를 저장함(-1이면 최상위 노드))

void set_init(int n) {
    for (int i = 0; i < n; i++) {
        parent[i] = -1; // 부모노드 배열 초기화
    }
}

struct Edge { // 연결된 간선의 정보를 담을 구조체 (이후 배열에 담아 관리함)
    int start, end, weight; // 연결할 간선의 시작, 끝, 가중치
};

typedef struct GrapeType { // 최단거리에서 Grape로 멍청하게 쓴거 고쳤는데 이거 중복 피할라고 Grape써야지 포도 딱대
    // 간선의 수
    int e;

    // 구조체 간선 배열 (간선들의 정보를 담음)(책에서는 2 * MAX_VERTICES로 되어있음)(실제에서는 보통 간선의 개수를 입력받거나 읽어들여 그에 맞춰 동적할당을 진행함)
    struct Edge edges[MAX_VERTICES * (MAX_VERTICES - 1) / 2];
}GrapeType;

// 간선 개수와 배열을 초기화
void graph_init(GrapeType* g) {
    g->e = 0; // 최초 간선개수 0개

    // 간선배열 초기화
    for (int i = 0; i < 2 * MAX_VERTICES; i++) {
        g->edges[i].start = 0;
        g->edges[i].end = 0;
        g->edges[i].weight = INF;
    }
}

void insert_edge(GrapeType* g, int start, int end, int weight) {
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

// 정점을 2개 선택하여 집합이 다르다면 연결 (내 코드에서는 중복기능이여서 선언만하고 사용 X)
void set_union(int start, int end) {
    int root1 = set_find(start);
    int root2 = set_find(end);

    if (root1 != root2) { // 속한 집합이 다르다면
        parent[root1] = root2; // 스타트 배열의 값이 엔드 배열이 됨 (즉 스타트의 부모로 엔드가 설정) 
    }
}

void kruskal(GrapeType* g) {
    printf("\n");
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
    printf("최종 parent:\n");
    for (int i = 0; i < MAX_VERTICES; i++) {
        printf("[%d]", parent[i]);
    }printf("\n");


    printf("아무 키나 눌러서 복귀");
    _getch();
}

// 크루스카아ㅏㅏㅏㅏㅏㅏㅏㅏㅏㅏㅏㅏㅏㅏㅏㅏㅏㅏㅏㅏㅏㅏㅏ



// Distance 상태 출력함수
void print_status(GraphType* g, int* distance) {
    for (int i = 0; i < g->n; i++) {
        if (distance[i] == INF)
            printf("[INF]");
        else
            printf("[%3d]", distance[i]);
    }printf("\n");
}

// Floyd weight 배열 출력 함수
void print_floyd(GraphType* fg) {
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

// 가장 작은 디스턴스를 갖는 정점 넘버를 리턴 (거대한 정점을 기준 또한 이걸로 가장 싼 간선을 선택할 수 있다)
// prim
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
    printf("\n");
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

    } // end prim for


    printf("아무 키나 눌러서 복귀");
    _getch();
}

// Dijkstra
void Dijkstra(GraphType* g, int start) {
    printf("\n");
    int distance[MAX_VERTICES];
    int found[MAX_VERTICES];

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

    printf("Distance: \n");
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

    printf("아무 키나 눌러서 복귀");
    _getch();
}

// Floyd
void Floyd(GraphType g) {
    printf("\n");
    GraphType fg = g; // Floyd Graphtype을 선언하여 복사 (weight 전체를 수정해야하므로)

    for (int k = 0; k < fg.n; k++)
        for (int i = 0; i < fg.n; i++)
            for (int j = 0; j < fg.n; j++)
                if (fg.weight[i][j] > fg.weight[i][k] + fg.weight[k][j])
                    fg.weight[i][j] = fg.weight[i][k] + fg.weight[k][j];

    print_floyd(&fg);
    printf("아무 키나 눌러서 복귀");
    _getch();
}


void mst_menu(GraphType* g, GrapeType* gg) {
    int input = -1;

    while (input != 3) {

        system("cls");
        printf("*** 그래프 최단경로 알고리즘 ***\n1. MST\n    1) Kruskal 알고리즘\n    2) Prim 알고리즘\n    3) 돌아가기\n>> 알고리즘 선택 : ");
        scanf("%d", &input);

        if (input > 3) { system("cls"); printf("잘못된 입력입니다\n"); Sleep(1000); }

        if (input == 1) {
            // 크루스칼
            /*
            자 이자식 이식이 문제구나
            뭔 구조체 생겨먹은것도 지혼자 동떨어져있어서 성가시구나
            */
            kruskal(gg);
            input = -1;
        }
        else if (input == 2) {
            // 프림
            prim(g, 0);
            input = -1;
        }
    } // end while
}

void path_menu(GraphType* g) {
    int input = -1;

    while (input != 3) {

        system("cls");
        printf("*** 그래프 최단경로 알고리즘 ***\n1. Shortest Path\n    1) Dijikstra 알고리즘\n    2) Floyd 알고리즘\n    3) 돌아가기\n>> 알고리즘 선택 : ");
        scanf("%d", &input);

        if (input > 3) { system("cls"); printf("잘못된 입력입니다\n"); Sleep(1000); }

        if (input == 1) {
            // 다이스트라
            Dijkstra(g, 0); // 내부에서 디스턴스 파운드 만들어 써서 매개변수 없앰
            input = -1;
        }
        else if (input == 2) {
            // 플로이드
            Floyd(*g);
            input = -1;
        }
    } // end while
}

void menu(GraphType* g, GrapeType *gg) {
    int input = -1;

    while (input != 3) {
        system("cls");
        printf("*** 그래프 최단 경로 알고리즘 ***\n1. MST\n2. Shortest Path\n3. Quit\n>> 번호를 선택 : ");
        scanf("%d", &input);

        if (input > 3) { system("cls"); printf("잘못된 입력입니다\n"); Sleep(1000); }

        if (input == 1) {
            // mst 함수 넣고
            mst_menu(g, gg);
        }
        else if (input == 2) {
            // 최단경로 함수 넣고
            path_menu(g);
        }

    } // end while
}

// main
int main() {
    // 교재에서는 전역변수로 썼는데 난 싫어서 걍 메인에서 만들어서 매개변수로 보냄 (이거 위에 만들어서 없애도 될 것 같은데)
    int distance[MAX_VERTICES]; // 최단거리 완성용 배열
    int found[MAX_VERTICES];  // 방문여부 저장용 배열

    GraphType g = { // 정점개수랑 weight배열 채우기
        7,
        {
            {  0,   7, INF,   5, INF, INF, INF},

            {  7,   0,   8,   9,   7, INF, INF},

            {INF,   8,   0, INF,   5, INF, INF},

            {  5,   9, INF,   0,  15,   6, INF},

            {INF,   7,   5,  15,   0,   8,   9},

            {INF, INF, INF,   6,   8,   0,  11},

            {INF, INF, INF, INF,   9,  11,   0}
        }
    };

    GrapeType* gg; // 간선 배열과 간선의 수를 저장함
    gg = (GrapeType*)malloc(sizeof(GrapeType));
    graph_init(gg); // 각 간선의 배열들을 0, 0, INF 으로 초기화 (연결된 것이 현재 하나도 없으며, 각 정점간 이동의 비용이 무한대이다)

    // 그래프의 간선을 연결 (간선배열, 출발, 끝, 가중치 (무방향이지만 부모노드(트리)를 구성해야하므로 방향 그래프처럼 연결해야함))
    insert_edge(gg, 0, 1, 7);
    insert_edge(gg, 0, 3, 5);
    insert_edge(gg, 1, 2, 8);
    insert_edge(gg, 1, 3, 9);
    insert_edge(gg, 1, 4, 7);
    insert_edge(gg, 2, 4, 5);
    insert_edge(gg, 3, 4, 15);
    insert_edge(gg, 3, 5, 6);
    insert_edge(gg, 4, 5, 8);
    insert_edge(gg, 4, 6, 9);
    insert_edge(gg, 5, 6, 11);



    menu(&g, gg);

    

    return 0;
}




/*

1: 0, 7, i, 5, i, i, i
2: 7, 0, 8, 9, 7, i, i
3: i, 8, 0, i, 5, i, i
4: 5, 9, i, 0, 15, 6, i
5: i, 7, 5, 15, 0, 8, 9
6: i, i, i, 6, 8, 0, 11
7: i, i, i, i, 9, 11, 0




*/
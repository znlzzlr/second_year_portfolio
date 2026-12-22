#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h> // exit함수 사용을 위해
#include <string.h>
//#include <Windows.h>
#include <thread>
#include <chrono>
#define MAX_STACK_SIZE MAZE_SIZE*10 // 미로 커지면 감당해야함 ㅇㅇ
#define MAZE_SIZE 30
typedef struct {
    short r; // 2바이트 숫자변수
    short c;
}element; // 맥락의 파악을 편하게 하기 위해, 가독성을 위해 element에 char 기능을 적용 //숫자 두개로 된 덩어리가 데이터로 들어가야 하니까 element를 구조체로 설정
typedef struct {
    element data[MAX_STACK_SIZE];
    int top;
}StackType;
void init(StackType* top_value) { 
    top_value->top = -1;
    return;
}
int is_full(StackType* s) {
    return s->top == MAX_STACK_SIZE - 1;
}
int is_empty(StackType* s) {
    return s->top == -1;
}
void push(StackType* s, element item) {
    if (is_full(s)) {
        printf("꽉찼다 나가라");
        return;
    }
    else {


        s->data[++(s->top)] = item;
        return;
    }

}
element pop(StackType* s) {
    if (is_empty(s)) {
        printf("비었다 나가라");
        exit(1);
        
    }
    else {
        return s->data[s->top--];
    }
}


//////////////////////////미로////////////////////////////////////////////////////미로////////////////////////////////////////////////////미로//////////////////////////s

char maze[MAZE_SIZE][MAZE_SIZE];

void makemainpath(element start, element talchul) {
    
    while (start.r != talchul.r || start.c != talchul.c) { // 수정중인 좌표랑 도착점 닿을때까지 ㅇㅇ

        int dice = rand() % 100; // 확률 ㅇㅇ

        

        if (dice < 31) {
            // 상하 40
            if (start.r < talchul.r) start.r++;
            else start.r--;
        }
        else if (dice < 50) {
            // 상하 10
            if (start.r < talchul.r) start.r--;
            else start.r++;
        }
        else if (dice < 81) {
            // 좌우 40
            if (start.c < talchul.c) start.c++;
            else start.c--;
        }
        else {
            // 좌우 10
            if (start.c < talchul.c) start.c--;
            else start.c++;
        } 
        // 대충 높은 가중치엔 탈출구 쪽으로 낮으면 반대 ㅇㅇ
        // 30 30 20 20으로 수정
        // 와 25 25 25 25 로 수정하니까 거의 뭐 0도배네
        if (start.r < 0) 
            start.r = 0;
        if (start.r >= MAZE_SIZE) 
            start.r = MAZE_SIZE - 1;
        if (start.c < 0)
            start.c = 0;
        if (start.c >= MAZE_SIZE)
            start.c = MAZE_SIZE - 1;
        // 애네 뭐드라
        // 아 테두리에 안 나가게 한거다 ㅇㅇ
        
        maze[start.r][start.c] = '0'; // 고른거 뚫기 ㅇㅇ
    } //end while
    maze[talchul.r][talchul.c] = 'x'; // 탈출구 부활
}

void makesubpath(int RUN) {

    int dicev;// 0 ~ mazesize - 1 버티컬
    int diceh;// 0 ~ mazesize - 1 호라이즌

    do {
        dicev = rand() % (MAZE_SIZE - 2) + 1;
        diceh = rand() % (MAZE_SIZE - 2) + 1;
    } while (maze[dicev][diceh] != '0');
    // 가지 뻗을 곧 뽑기

    int dice = rand() % 4; // 방향 미리 정해놓고
    //int RUN = rand() % MAZE_SIZE;

    for (int i = 0; i < RUN; i++) {
        // 너무 뭉쳐서 나온다
        // 방향을 너무 지 맘대로 바꿔서 그런듯?
        // 여기서 15% 당첨되면 그 때 방향 바꾸면 될 듯?
        // 응 15%는 개높은 확률이란다 3%하렴\
        // 조금만 높아져도 뭉쳐버리니까 음 ㅇㅇ
        // 얠 더 낮추고 너 여러번 부르셈 >> 별로임 ㅇㅇ
        if (rand() % 100 < 10) 
            dice = rand() % 3;
        
        switch (dice) {
        case 0: dicev++; break; // 상
        case 1: diceh++; break; // 우
        case 2: dicev--; break; // 하
        case 3: diceh--; break; // 좌

        

        } // 스위치 끝
        if (dicev > 0 && dicev < MAZE_SIZE - 1 && diceh > 0 && diceh < MAZE_SIZE - 1) {  
            maze[dicev][diceh] = '0'; // 뚫기 ㅇㅇ
        }
    } // 포 끝

}

char makemaze(element start, element talchul) {
    for (int i = 0; i < MAZE_SIZE; i++) {
        for (int j = 0; j < MAZE_SIZE; j++) {
            maze[i][j] = '1';
        }
    } // 미로 초기화

    maze[talchul.r][talchul.c] = 'x'; //탈출구 설정

    makemainpath(start, talchul); // 메인패스 ㅇㅇ


    if (MAZE_SIZE > 15) { // 메이즈 사이즈가 너무 작으면 0이 너무 많아지니까
        for (int i = 1; i < MAZE_SIZE / 2 + 2; i++) {
            makesubpath(rand() % MAZE_SIZE / i + 1 + MAZE_SIZE / i);
        }
    }
    else { // 메이즈 사이즈가 작으면 서브패스 한번만 불러옴
        makesubpath(rand() % MAZE_SIZE / 2 + MAZE_SIZE / 2);
    }
    // 아 현재 시간 새벽 4시 30분 주석이 너무 쓰기 귀찮다
    // 지금 미로생성코드에서 70%는 주석 안 쓴 것 같은데
    // 미래의 나는 알아서 알아 보겠지 뭐
    // 아냐 그래도 달긴 달아야 해
    return 0;
}

//////////////////////////미로////////////////////////////////////////////////////미로////////////////////////////////////////////////////미로//////////////////////////

// char maze[MAZE_SIZE][MAZE_SIZE] =
// {
//     {'1', '1', '1', '1', '1', '1'},
//     {'e', '0', '1', '0', '0', '1'},
//     {'1', '0', '0', '0', '1', '1'},
//     {'1', '0', '1', '0', '1', '1'},
//     {'1', '0', '1', '0', '0', 'x'},
//     {'1', '1', '1', '1', '1', '1'}
// 
// 
// };
// 6*6 미로 생성 (e는 시작점)

element entry = { 0, 0 }; // 전자가 상하, 후자가 좌우
element talchul = { MAZE_SIZE - 1, MAZE_SIZE - 1 };
element here; // 현재 위치를 나타낼 변수


void push_loc(StackType* s, int r, int c) {
    if (r < 0 || c < 0 || r > MAZE_SIZE-1 || c > MAZE_SIZE - 1) {
        return;
    }
    if (maze[r][c] != '1' && maze[r][c] != '.') {
        element tmp;
        tmp.r = r;
        tmp.c = c;
        push(s, tmp);
    }
    else {
        return;
    }
}

void maze_print(char maze[MAZE_SIZE][MAZE_SIZE]) {
    for (int i = 0; i < MAZE_SIZE; i++) {
        for (int j = 0; j < MAZE_SIZE; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("|\n");
    }
    
} 



void last_maze_print(char maze[MAZE_SIZE][MAZE_SIZE]) {
    for (int i = 0; i < MAZE_SIZE; i++) {
        for (int j = 0; j < MAZE_SIZE; j++) {
            if (maze[i][j] == '0') {
                maze[i][j] = '.';
            }
            printf("%c ", maze[i][j]);
        }
        printf("|\n");
    }

}



int main() {

    srand(time(NULL));

    printf("버튼을 눌러 진행\n");
    
    

    makemaze(entry, talchul);

    int r, c; // 좌표 넣을 변수
    StackType s; // 위치 넣을 스택 (data 는 short r, short c로 구성)
    init(&s);
    here = entry; //(1, 0)

    

    while (maze[here.r][here.c] != 'x') 
    //for(int i = 0; i < 10; i++) 
    {
        r = here.r;
        c = here.c;

        maze[r][c] = '%';
        maze_print(maze);
        maze[r][c] = '.'; // 내 기존자리에 . 찍기
        //맵 출력해보자
        

        // 이동할 수 있는(행, 열)의 값을 찾아 push
        push_loc(&s, r - 1, c); // 상
        push_loc(&s, r + 1, c); // 하
        push_loc(&s, r, c - 1); // 좌
        push_loc(&s, r, c + 1); // 우

        

        // pop(&s); // 쇼츠 r이랑 쇼츠 c가 리턴 // 아닌가 대체 뭐가 나오는거지 // s.data->r, s.data->c 이렇게 해야 접근되네 ㅇㅇ // 여기서 오류가 생겼던거임 
        if (is_empty(&s)) {
            printf("실패\n");
            return 0;
        }
        else {
            here = pop(&s);
        }
        // printf("상하: %d 좌우: %d\n", s.data->r, s.data->c); // 스택에 들어있는거 엿보기
        
        //////////////////////////////////////////////////////////////////////////////////////
        // 자 이제 쭉쭉 가기는 잘 가는데
        // 왜 막힌곳을 만나면 pop을 안 하고 걍 멈춰버리는가
        // 왜 3, 1에서 4, 1이 아닌 3, 1만 계속 입력 받는가
        // s.data는 s.data의 이름 즉 0번이니까 걔만 보고있음
        // 즉 갈림길에서 push가 2개 되버리면 pop을 해도 0번인 아래 있는걸로 가져와버림
        // 그러니까 pop한건 here에 저장해서 here를 통해서 접근하도록 해야 함

        for (int i = 0; i < MAZE_SIZE * 2; i++) {
            printf("-");
        }printf("\n");
        
        
        
        // 입력에 따라 단계별 실행
        //getchar();





    }
    for (int i = 0; i < MAZE_SIZE * 2; i++) {
        printf("*");
    }printf("\n");
    for (int i = 0; i < MAZE_SIZE * 2; i++) {
        printf("*");
    }printf("\n");

    printf("탈출했습니다\n");
    printf("미로 형태:\n");

    last_maze_print(maze);
    return 0;
}

// push를 끝내면 pop을 진행해 e를 이동, 이동하기 전 위치는 .으로 변경
// 해당 위치에서 탐색을 다시 진행하고 로직을 반복
// 만약 이동이 불가능한 상태에 도달하면 푸쉬되는 값 없이 pop을 진행해 해당 위치(지나왔던 갈림길)로 이동한다

// 미로생성

// 일단 싹 다 1로 해놓고
// 시작점만 정해준 다음에 
// 그 시작점에서 가지 뻗듯이 나아가다가
// 맨 첨으로 벽 끝에 닿으면 거길 탈출구로 하면 되지 않을까
// 
// 근데 벽끝인건 어케 판별하지
// 하나의 위치 좌표가 0이거나 5이면 벽끝 > 근데 이러면 특정 벽에 너무 닿기 쉽지 않나 >> 시작점을 벽 끝 중간부에서 시작하고 그 벽은 탈출구로 안 쓰면 되지
// 
// 벽 끝에 동시에 닿으면 어카지
// 하나 뻗고 판별하고 하나 뻗고 판별하고
// 
// 뭔 조건으로 하나 뻗을지 두개 뻗을지 세개 뻗을지 정하지
// 세개는 미로도 좁은데 복잡해지니까 조건에서 빼버리자
// 두개 조건은? 막다른길 조건은? 막다른길 나와도 하나는 안 멈추게 해야한는데 이건 어케하지
// 
// 
// 아니면 아싸리 시작점, 도착점 정해주면 두개 연결해주고 일정 확률로 옆에 뚫어나가는것도 괜찮을 듯
// 
// 시작점, 도착점 좌표 입력받고
// 80% 확률로 도착점 방향 20%확률로 반대방향으로 뚫어나가면 괜찮지 않을까
// 일단 다른 과제부터 하고올까
// 
// 방향키 입력에 따라 이동하게하는건 방향키 입력받은 곳을 탐색하게하면 되지 않을까
// 만약에 push가 가능하면 다른곳도 다 push해두고 막다른 길에 도착하면 자동으로 과거에 가지 않았던 갈림길을 pop해서 그리로 보내면 될 것 같은데
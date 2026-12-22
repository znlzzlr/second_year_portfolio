#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <windows.h>
#include <mmsystem.h>
#pragma comment(lib, "winmm.lib") // 윈도우 멀티미디어 라이브러리 강제 링크

typedef char element[50];
typedef struct DListNode {
    element data;
    struct DListNode* llink;
    struct DListNode* rlink;
    char url[100]; // 파일 path로 쓰자
} DListNode;

// 현재 재생되고 있는 노래를 나타낼 구조체
DListNode* current;
// 임시로 활용할 노드
DListNode* temp;
// url저장용


void init(DListNode* phead)
{
    phead->llink = phead;
    phead->rlink = phead;
}

void print_dlist(DListNode* phead)
{
    DListNode* p;
    for (p = phead->rlink; p != phead; p = p->rlink) {
        if (p == current) {
            printf("<-|#%s#|-> ", p->data);
            // #이 붙어서 나오면 현재 플레이중인 곡
        }
        else {
            printf("<-|%s|-> ", p->data);
        }
    }
    printf("\n\n");
}

void dinsert(DListNode* before, const element data, const char url[]) // 문자열이니까 const로 받음
{
    DListNode* newnode = (DListNode*)malloc(sizeof(DListNode));
    strcpy(newnode->data, data); // 문자니까 strcpy
    strcpy(newnode->url, url);
    newnode->llink = before;
    newnode->rlink = before->rlink;
    before->rlink->llink = newnode;
    before->rlink = newnode;
}

void ddelete(DListNode* head, DListNode* removed)
{
    if (removed == head) return;
    removed->llink->rlink = removed->rlink;
    removed->rlink->llink = removed->llink;
    free(removed);
}

// main
int main(void)
{
    DListNode* head = (DListNode*)malloc(sizeof(DListNode));
    init(head);

    // dinsert(head, "Somebody That I Used To Know", "https://www.youtube.com/watch?v=8UVNT4wvIGY");
    // dinsert(head, "deja vu", "http://youtube.com/watch?v=cii6ruuycQA");
    // dinsert(head, "Closer", "https://www.youtube.com/watch?v=PT2_F-1esPk");
    dinsert(head, "THE RUST",   "M:\\znlzzlr(M)\\School\\0_.2학년 1학기\\자료구조\\과제\\플레이리스트\\mp3파일\\THE RUST.mp3");
    // dinsert(head, "FLAG",       "M:\\znlzzlr(M)\\School\\0_.2학년 1학기\\자료구조\\과제\\플레이리스트\\mp3파일\\Flag.mp3");
    dinsert(head, "Liar's Lie", "M:\\znlzzlr(M)\\School\\0_.2학년 1학기\\자료구조\\과제\\플레이리스트\\mp3파일\\Liar's Lie.mp3");
    dinsert(head, "THE FLOWER", "M:\\znlzzlr(M)\\School\\0_.2학년 1학기\\자료구조\\과제\\플레이리스트\\mp3파일\\THE FLOWER.mp3");
              
    
    current = head->rlink;

    // print_dlist(head); 

    char ch = 'a';
    do {
        char status_buf[32];
        char path_buf[150];

        print_dlist(head);

        printf("명령입력 (>,<,p,i,d,q,s): ");
        ch = getchar(); // 한글자만 읽어서 저장
        getchar(); // 한글자만 입력할때 입력하는 엔터가 버퍼에 들어가버리므로 그걸 받기위한거

        if (ch == '>') {
            current = current->rlink; // 커런트 오른쪽으로 밀기
            if (current == head) { // 커런트가 헤드일 시 예외처리
                current = current->rlink;
            }

            // 재생중에 넘어가면 넘어간곡 재생
            mciSendStringA("status mp3 mode", status_buf, sizeof(status_buf), NULL);
            if (strcmp(status_buf, "playing") == 0) {
                printf("playing: %s\n", current->data);
                mciSendStringA("stop mp3", NULL, 0, NULL);  // 재생 중지
                mciSendStringA("close mp3", NULL, 0, NULL); // 메모리 해제 및 장치 닫기
                sprintf(path_buf, "open \"%s\" type mpegvideo alias mp3", current->url); // 문자열 만들기

                mciSendStringA(path_buf, NULL, 0, NULL);
                mciSendStringA("play mp3", NULL, 0, NULL);  // 재생
            }

        }

        else if (ch == '<') {
            current = current->llink; // 커런트 왼쪽으로 밀기
            if (current == head) {
                current = current->llink;
            }

            mciSendStringA("status mp3 mode", status_buf, sizeof(status_buf), NULL);
            if (strcmp(status_buf, "playing") == 0) {
                printf("playing: %s\n", current->data);
                mciSendStringA("stop mp3", NULL, 0, NULL);  // 재생 중지
                mciSendStringA("close mp3", NULL, 0, NULL); // 메모리 해제 및 장치 닫기
                sprintf(path_buf, "open \"%s\" type mpegvideo alias mp3", current->url); // 문자열 만들기

                mciSendStringA(path_buf, NULL, 0, NULL);
                mciSendStringA("play mp3", NULL, 0, NULL);  // 재생
            }
        }

        else if (ch == 'i') {
            char name[100];
            char url[100];

            printf("곡 제목: ");
            fgets(name, sizeof(name), stdin);
            name[strcspn(name, "\n")] = '\0'; // 맨 뒤에 붙는 엔터(\n) 제거

            // 곡 경로 입력받기
            printf("곡 파일 경로: ");
            fgets(url, sizeof(url), stdin);
            url[strcspn(url, "\n")] = '\0'; // 맨 뒤에 붙는 엔터(\n) 제거

            printf("입력한 곡을 저장했습니다\n");
            dinsert(head, name, url);
        }
        else if (ch == 'd') {
            // if (current == head->llink && current == head -> rlink){
            if (head->rlink == head) {
                printf("삭제할 곡이 없습니다");
            }
            else {
                printf("현재 선택된 곡을 삭제하였습니다\n");
                temp = head->rlink;

                while (temp != current) {
                    temp = temp->rlink;
                }

                current = current->rlink;

                if (current == head) {
                    current = current->rlink;
                }
                ddelete(head, temp);
                // 노드 삭제
            }
        }
        else if (ch == 'p') {

            printf("음악을 재생합니다\n");
            printf("playing: %s\n", current->data);
            mciSendStringA("stop mp3", NULL, 0, NULL);  // 재생 중지
            mciSendStringA("close mp3", NULL, 0, NULL); // 메모리 해제 및 장치 닫기
            sprintf(path_buf, "open \"%s\" type mpegvideo alias mp3", current->url); // 문자열 만들기
            
            mciSendStringA(path_buf, NULL, 0, NULL);
            mciSendStringA("play mp3", NULL, 0, NULL);  // 재생
            
            
        }

        else if (ch == 's') {
            printf("재생을 중지합니다\n");
            mciSendStringA("stop mp3", NULL, 0, NULL);  // 재생 중지
            mciSendStringA("close mp3", NULL, 0, NULL); // 메모리 해제 및 장치 닫기
        }
        
    } while (ch != 'q'); // q입력까지 반복

   mciSendStringA("stop mp3", NULL, 0, NULL);  // 재생 중지
   mciSendStringA("close mp3", NULL, 0, NULL); // 메모리 해제 및 장치 닫기

    free(head);
    return 0;
}



// mp3플레이
// char command_buf[150]; // 완성된 명령어를 담을 충분한 크기의 방
// // 명령어 템플릿에 영상 ID를 끼워 넣어서 command_buf에 저장
// snprintf(command_buf, sizeof(command_buf), /*"open https://www.youtube.com/watch?v*=*/"open %s", current->url);
// printf("실행할 명령어: %s\n", command_buf); 
// system(command_buf);

// mciSendString("open \"경로/노래.mp3\" type mpegvideo alias mp3", NULL, 0, NULL);
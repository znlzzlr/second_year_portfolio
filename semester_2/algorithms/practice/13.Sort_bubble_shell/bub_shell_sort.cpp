#include <stdio.h>
#include <stdlib.h>

#define LIST_SIZE 6
#define SWAP(x, y, temp) ((temp) = (x), (x) = (y), (y) = (temp))

// 출력
void print_list(int* list, int n) {
    for (int i = 0; i < n; i++) {
        printf("[%d]", list[i]);
    }printf("\n");
}

// 버블정렬
void bubble_sort(int* list, int n) {
    int temp;
    printf("최초 상태:"), print_list(list, n); // 최초상태 출력

    for (int i = n; i > 1; i--) {
        for (int j = 0; j < i - 1; j++) { // 반복을 전체가 아닌 단계에 따라 줄여 정렬된 뒷부분은 체크하지 않음
            if (list[j] > list[j + 1]) // 두개 비교
                SWAP(list[j], list[j + 1], temp); // 스왑
        }
        printf("%d회 실행: ", n - i + 1), print_list(list, n); // 단계별 출력
    }
    printf("최종 상태:"), print_list(list, n); // 최종본 출력
}

// 쉘정렬 (코드 수업 안 함)
void shell_sort(int* list, int n) {

}

int main() {

    int list[LIST_SIZE] = { 5, 3, 8, 1, 2, 7 };
    shell_sort(list, LIST_SIZE);
    // bubble_sort(list, LIST_SIZE);

    return 0;
}
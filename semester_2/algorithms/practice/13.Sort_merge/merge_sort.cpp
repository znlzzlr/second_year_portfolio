#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 8

void print_list(int* list) {
    for (int i = 0; i < MAX_SIZE; i++) {
        printf("[%d]", list[i]);
    }
}

int sorted[MAX_SIZE]; // 정렬용 추가 메모리

// 합병 코드
void merge(int* list, int left, int mid, int right) {
    int i, j, k, l;
    i = left;    // 좌측 부분 배열의 시작
    j = mid + 1; // 우측 부분 배열의 시작
    k = left;    // sorted 인덱스 컨트롤

    // 분할된 배열에서 더 낮은 값을 순서대로 sorted에 삽입
    while (i <= mid && j <= right) {
        if (list[i] <= list[j]) // k는 정렬되는 배열을 의미
            sorted[k++] = list[i++]; // 좌측이 더 작음 (좌측배열 인덱스 증가)
        else
            sorted[k++] = list[j++]; // 우측이 더 작음 (우측배열 인덱스 증가)
    }

    // 남은 배열 전부 넣는 코드
    if (i > mid) { // 좌측 배열이 끝났을 경우
        for (l = j; l <= right; l++)
            sorted[k++] = list[l];
    }
    else { // 우측 배열이 끝났을 경우
        for (l = i; l <= mid; l++)
            sorted[k++] = list[l];
    }

    // 정렬된 배열을 원본에 복사
    for (l = left; l <= right; l++) {
        list[l] = sorted[l];
    }
}

// 합병정렬
void merge_sort(int* list, int left, int right) {
    int mid;

    if (left < right) {
        mid = (left + right) / 2;
        merge_sort(list, left, mid);    // 왼쪽 부분 배열
        merge_sort(list, mid + 1, right); // 오른쪽 부분배열
        merge(list, left, mid, right);  // 합병
    }
}

int main() {

    int list[] = { 27, 10, 12, 20, 25, 13, 15, 22 };

    merge_sort(list, 0, MAX_SIZE - 1);
    print_list(list);

    return 0;
}
#include <stdio.h>
#include <stdlib.h>

#define SWAP(x, y, t) ( (t) = (x), (x) = (y), (y) = (t))
#define MAX_SIZE 9

// 출력함수
void print_data(int list[], int n) {
    for (int i = 0; i < n; i++) {
        printf("[%d]", list[i]);
    }printf("\n");
}

// 피벗을 기준으로 리스트의 좌우를 정리하고 (do whlie SWAP) 
// 피벗을 옮긴 후 (마지막 SWAP)
// 피벗의 위치를 리턴 (return)
int partition(int list[], int left, int right) {
    int pivot, temp;
    int low = left; // 1번이 피벗으로 빠질거니까 ++해서 시작할건데
    int high = right + 1; // 로우와 통일하여 --로 시작하기 위해 +1하여 대입해둠

    pivot = list[left]; // 분할된 리스트 범위의 처음 값을 피벗

    do { // 하이가 로우와 겹칠때까지 진행할 것


        // 피벗보다 큰 값이 뜰때까지 low를 증가 (로우가 라이트를 넘어가지 않게 안전장치)
        do {
            low++;
        } while (low <= right && list[low] < pivot);


        // 피벗보다 작은 값이 뜰때까지 high를 감소 (하이가 레프트를 넘어가지 않게 안전장치)
        do {
            high--;
        } while (high >= left && list[high] > pivot);


        // 로우값, 하이값 교체
        if (low < high) // 반복문 조건이 아래에 있어서 여기서도 검사
            SWAP(list[low], list[high], temp);


    } while (low < high); // 둘이 겹칠때까지 반복 (end out while)



    // 마지막으로 피벗을 해당하는 위치로 이동
    SWAP(list[left], list[high], temp);

    return high; // 피벗의 위치를 리턴 (해당 위치를 기반으로 새로 발생한 리스트들을 재귀시킬거임)
}

// 퀵소트 (n은 회차 구분을 위해 내가 넣은 파라미터임)
void quick_sort(int list[], int left, int right, int n) {
    if (left < right) { // 정상 수행을 판별하는 if

        // 정보 출력
        printf("pivot: %d  ", list[left]);
        print_data(list, MAX_SIZE);

        // 피벗을 기준으로 좌우를 정리하고 피벗의 위치를 리턴
        int q = partition(list, left, right);

        quick_sort(list, left, q - 1, n + 1); // 왼쪽은 처음부터 피벗 직전까지
        if (n == 0)
            printf("1회차 좌측 완료\n");

        quick_sort(list, q + 1, right, n + 1); // 오른쪽은 피벗 직후부터 끝까지
        if (n == 0)
            printf("1회차 우측 완료\n");
    }

}

// main
int main() {
    int n = MAX_SIZE;
    int list[] = { 5, 3, 8, 4, 9, 1, 6, 2, 7 };

    quick_sort(list, 0, n - 1, 0);
    return 0;
}


#include <stdio.h>
#include <stdlib.h>

// 매크로 (함수랑 유사허이)
// 문자든 함수든 매크로는 사용시 설정해둔 내용으로 치환하는 것임 >> 함수 호출보다 가벼움
// 전처리기가 문자의 치환을 수행 >> 순수하게 문자대로만 치환해서 컴파일시에 의도한대로 되지 않을 수 있음
// 그래서 변수들한테, 전체 식에 괄호를 갈겨놓음
#define SWAP(x, y, t) ( (t) = (x), (x) = (y), (y) = (t))

// 출력함수
void print_data(int list[], int n) {
    for (int i = 0; i < n; i++) {
        printf("[%d]", list[i]);
    }printf("\n");
}

// 선택정렬
void selection_sort(int list[], int n) {
    int i, j, least, temp;

    for (i = 0; i < n - 1; i++) {

        printf("%d회차: ", i); print_data(list, n);

        least = i; // 순서대로 각 자리를 탐색

        // j for: 현재 정렬이 되지 않은 리스트를 순회하여 최솟값 탐색 (최솟값의 자리를 기억해둠(least))
        for (j = i + 1; j < n; j++) {
            if (list[least] > list[j]) {
                least = j;
            }
        } // end jfor

        // 확정된 가장 작은 자리의 값과 현재 위치값을 스왑
        SWAP(list[i], list[least], temp);
    } // end ifor

    printf("최종 : "); print_data(list, n);
}

// 삽입정렬
void insertion_sort(int list[], int n) {
    int j, key;

    for (int i = 1; i < n; i++) { // 0번은 정렬되어 있으므로 1번부터 시작
        printf("%d회차: ", i); print_data(list, n);

        key = list[i]; // 현재 자리를 찾아야 하는 값을 키로 꺼내옴

        // j for: 앞부분의 정렬되어있는 리스트의 뒤부터 탐색하여 들어갈 수 있는 위치를 탐색
        for (j = i - 1; (j >= 0 && list[j] > key); j--) { 
            // j는 현재 탐색하는 값의 위치 앞부분부터 시작 (즉 정렬된 리스트의 우측끝부분)
            // 조건식이 살짝 특이한데 해당 값의 위치가 맨 처음 (j>=0)이거나 중간에 key가 들어가야하는 부분을 찾으면 루프를 탈출한다 (key가 리스트 요소보다 더 작은동안 루프)

            list[j + 1] = list[j];
            // 비교하는 값이 더 작아서 앞으로 가야한다면 앞자리[j]를 뒤쪽[j+1]으로 끌어내는 과정
        }
        list[j + 1] = key; // 탈출 타이밍에 j가 하나 더 줄어있으므로 J=1의 위치에 key를 할당시키는 모습
    } // end ifor

    printf("최종 : "); print_data(list, n);
}


// main
int main() {
    int size = 6;
    int list[] = { 5, 3, 8, 1, 2, 7 };

    insertion_sort(list, size);
    // selection_sort(list, size);


    return 0;
}


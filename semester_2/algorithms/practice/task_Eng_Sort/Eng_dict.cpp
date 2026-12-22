#include  <stdio.h>
#include <cstdlib>

#include <iostream>
#include <string>
#include <fstream> // 외부 파일에서 스트림 연결
#include <unordered_map>
#include <vector>
#include <time.h>

// #define 

using namespace std;

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

// 영단어 파일 읽어오는 read_file_to_map
//std::vector<std::string> read_file_to_map(string file_name, std::unordered_map<string, string>* engdict_map){
std::vector<std::pair<string, string>> read_file_to_map(string file_name, std::unordered_map<string, string>* engdict_map) {

    if (!engdict_map) exit(-1); // 맵에 null들어왔을 때 대비

    std::ifstream txtfile(file_name); // 외부 파일에 스트림 연결

    if (!txtfile.is_open()) { // 연결 성공여부 확인
        printf("파일 열기 실패");
        exit(-1);
    }

    string oneline;
    string eng = ""; string kor = "";
    size_t blank_pos;
    std::vector<std::pair<std::string, std::string>> eng_list;

    while (getline(txtfile, oneline)) { // txtfile 끝날때까지 한줄씩 꺼내서 oneline으로
        blank_pos = oneline.find(" "); //공백 위치 찾기

        if (blank_pos == string::npos) // 공백 못 읽었을때는
            continue;

        // 영어 한글 분리
        eng = oneline.substr(0, blank_pos);
        kor = oneline.substr(blank_pos + 1);

        (*engdict_map)[eng] = kor; // 맵에 추가

        ////
        eng_list.push_back({ eng, kor }); // 벡터에 추가
        ////
    }


    //  std::vector<std::string> eng_list;
    //  for (const auto& item : *engdict_map) {
    //      eng_list.push_back(item.first);
    //  }


    return eng_list;
}

// 영단어 50개 출력 test_print
//void test_print(vector<string> eng_list, unordered_map<string, string> engdict_map){
void test_print(vector <pair<string, string>>& eng_list) {
    int start = 0;
    int end = 50;
    for (int i = start; i < end; i++) {
        if (i < 10)
            cout << "000" << i << " " << eng_list[i].first << " " << eng_list[i].second << "\n";
        else if (i < 100)
            cout << "00" << i << " " << eng_list[i].first << " " << eng_list[i].second << "\n";
        else if (i < 1000)
            cout << "0" << i << " " << eng_list[i].first << " " << eng_list[i].second << "\n";
        else
            cout << i << " " << eng_list[i].first << " " << eng_list[i].second << "\n";
    }
}

// 1:  a가 더 앞서는 단어
// -1: b가 더 앞서는 단어
// 0:  둘이 동일한 단어
// 영단어 비교 compare 파라미터: (list, index, index)
int compare(int a, int b, const vector<pair<string, string>>& list) { // 10000벡터는 크니까 참조로 받아오기
    // list[i].first[j] // 와 아니 이게 오류가 안 나네 개신기 // vector pair string char 순서 해체

    int flag = 0;

    // 더 작은 크기의 단어로 길이 확인
    // a가 더 작을 때 
    int length = list[a].first.length();
    flag = 1;

    if (length == list[b].first.length())
        flag = 0; // 두개 길이가 같으면 0으로 설정해두고, 모든 위치의 알파벳이 같으면 0리턴
    else if (length > list[b].first.length()) {
        length = list[b].first.length();
        flag = -1; // b가 더 작을 때 
    }


    // 단어에서 동일한 위치 비교
    for (int i = 0; i < length; i++) {
        if (list[a].first[i] < list[b].first[i]) {
            return 1;
        }
        else if (list[a].first[i] > list[b].first[i]) {
            return -1;
        }
    }

    return flag;
}

void SWAP(int a, int b, vector <pair<string, string>>& list) {
    pair<string, string> temp;
    temp = list[a];
    list[a] = list[b];
    list[b] = temp;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


// 2 ~ 3개 정렬 알고리즘 비교니까 n^2, nlogn 2개씩 하면 되겠네
// 내가 좋아하는 버블, 퀵으로 하고 나머지 2개는 흠

//n^2 
// 버블정렬
void bubble_sort(vector <pair<string, string>>& list, int n) {
    // printf("최초 상태:"), print_list(list, n); // 최초상태 출력

    for (int i = n; i > 1; i--) {
        for (int j = 0; j < i - 1; j++) { // 반복을 전체가 아닌 단계에 따라 줄여 정렬된 뒷부분은 체크하지 않음
    //  for (int j = 0; j < 9999; j++) { // 리스트 전체 순회
            // if (list[j] > list[j + 1]) // 두개 비교
            if (compare(j, j+1, list) == -1) // 두개 비교
                SWAP(j, j + 1, list); // 스왑
        }
        // printf("%d회 실행: ", n - i + 1), test_print(list); // 단계별 출력
    }
    printf("최종 상태: \n"), test_print(list); // 최종본 출력
}

// 개선된 버블정렬
void good_bubble_sort(vector<pair<string, string>>& list, int n) {
    int index = n - 1; // 이번 패스에서 비교할 마지막 인덱스(j < bound 형태로 쓰기 위해 n - 1로 설정)
    while (index > 0) {
        bool flag = false;
        int last_swap = 0;
        for (int j = 0; j < index; j++) {
            if (compare(j, j + 1, list) == -1) {
                SWAP(j, j + 1, list);
                flag = true;
                last_swap = j;
            }
        }
        if (!flag) {
            break;
        }
        index = last_swap;
    }
    printf("최종 상태: \n");
    test_print(list);
}


// 삽입정렬
void insertion_sort(vector <pair<string, string>>& list, int n) {
    int j;
    pair<string, string> key;

    for (int i = 1; i < n; i++) { 
        // printf("%d회차: ", i); print_data(list, n);

        key = list[i];

        for (j = i - 1; (j >= 0 && list[j] > key); j--) { // 아 기껏 컴패어 만들어놓고 여기는 key때문에 적용하기가 영 애매하네 아쉽
            list[j + 1] = list[j];
        }
        list[j + 1] = key;
    } // end ifor

    printf("최종 : \n"); test_print(list);
}

// nlogn
// quick
int partition(vector<pair<string, string>>& list, int left, int right) {
    pair<string, string> pivot;
    
    
    int low = left; // 1번이 피벗으로 빠질거니까 ++해서 시작할건데
    int high = right + 1; // 로우와 통일하여 --로 시작하기 위해 +1하여 대입해둠

    pivot = list[left]; // 분할된 리스트 범위의 처음 값을 피벗

    do {
        do {
            low++;
        } while (low <= right && list[low] < pivot); // 아 compare는 int, int 로 받는데 여기도 피벗때문에 살짝 애매하네
        
        do {
            high--;
        } while (high >= left && list[high] > pivot);

        // 로우값, 하이값 교체
        if (low < high) // 반복문 조건이 아래에 있어서 여기서도 검사
            SWAP(low, high, list);

    } while (low < high); // 둘이 겹칠때까지 반복 (end out while)

    // 마지막으로 피벗을 해당하는 위치로 이동
    SWAP(left, high, list);

    return high; // 피벗의 위치를 리턴 (해당 위치를 기반으로 새로 발생한 리스트들을 재귀시킬거임)
}

// 퀵소트 (n은 회차 구분을 위해 내가 넣은 파라미터임)
void quick_sort(vector<pair<string, string>>& list, int left, int right, int n) {
    if (left < right) { // 정상 수행을 판별하는 if

        // 정보 출력
        if (n == 0)
            cout << "pivot: " << list[left].first << "\n";

        // 피벗을 기준으로 좌우를 정리하고 피벗의 위치를 리턴
        int q = partition(list, left, right);
        quick_sort(list, left, q - 1, n + 1); // 왼쪽은 처음부터 피벗 직전까지
        quick_sort(list, q + 1, right, n + 1); // 오른쪽은 피벗 직후부터 끝까지
    }

}




// merge
vector<pair<string, string>> sorted; // 정렬용 추가 메모리
void merge(vector<pair<string, string>>& list, int left, int mid, int right) {
    int i, j, k, l;
    i = left;    // 좌측 부분 배열의 시작
    j = mid + 1; // 우측 부분 배열의 시작
    k = left;    // sorted 인덱스 컨트롤

    // 분할된 배열에서 더 낮은 값을 순서대로 sorted에 삽입
    while (i <= mid && j <= right) {
        if (compare(i, j, list)) // k는 정렬되는 배열을 의미
            sorted[k++] = list[i++]; // 뭐지 이거 왜 안 되지 list도 벡터고 sorted도 벡터인데
        // 이항 '=': 오른쪽 피연산자로 '_Ty' 형식을 사용하는 연산자가 없거나 허용되는 변환이 없습니다.
        // 위에서는 다 잘 됐는데 왜 이러는거지
        // 변수에 담는거는 괜찮은데 배열에 담는거는 안된다는건가
        // 그럼 first second 나눠서 넣어볼까
        // 아 나 멍청이인가 벡터 10000개 배열로 만들었네 ㅋㅋㅋㅋ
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
void merge_sort(vector<pair<string, string>>& list, int left, int right) {
    int mid;

    if (left < right) {
        mid = (left + right) / 2;
        merge_sort(list, left, mid);    // 왼쪽 부분 배열
        merge_sort(list, mid + 1, right); // 오른쪽 부분배열
        merge(list, left, mid, right);  // 합병
    }
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

// main
int main() {
    vector<pair<string, string>> eng_list; // 벡터
    string file_name = "pluginfile.txt"; // 파일명
    std::unordered_map<string, string> engdict_map; // 언오더드 맵 변수 생성 햐 가상 씨퓨 만들때 썼었는데 (벡터 방식으로 바꿔서 맵은 안 쓰고있음)
    eng_list = read_file_to_map(file_name, &engdict_map);
    int list_size = eng_list.size();
    
    double result1; // 시간 측적용
    double result2; // 시간 측적용
    double result3; // 시간 측적용
    double result4; // 시간 측적용
    double result5; // 시간 측적용

    clock_t start;
    clock_t end;

    start = clock();
    vector<pair<string, string>> bubble_data = eng_list;
    bubble_sort(bubble_data, list_size);
    end = clock();
    result1 = ((double)end - (double)start) / CLOCKS_PER_SEC;
    
    start = clock();
    vector<pair<string, string>> insert_data= eng_list;
    insertion_sort(insert_data, list_size);
    end = clock();
    result2 = ((double)end - (double)start) / CLOCKS_PER_SEC;

    start = clock();
    vector<pair<string, string>> quick_data = eng_list;
    quick_sort(quick_data, 0, list_size - 1, 0);
    printf("최종 : \n"); test_print(quick_data);
    end = clock();
    result3 = ((double)end - (double)start) / CLOCKS_PER_SEC;

    start = clock();
    vector<pair<string, string>> merge_data = eng_list;
    quick_sort(merge_data, 0, list_size - 1, 0);
    printf("최종 : \n"); test_print(merge_data);
    end = clock();
    result4 = ((double)end - (double)start) / CLOCKS_PER_SEC;

    start = clock();
    vector<pair<string, string>> gaesun_bubble_data = eng_list;
    bubble_sort(gaesun_bubble_data, list_size);
    end = clock();
    result5 = ((double)end - (double)start) / CLOCKS_PER_SEC;


    printf("버블 소요시간: %lf\n", result1);
    printf("삽입 소요시간: %lf\n", result2);
    printf("퀵   소요시간: %lf\n", result3);
    printf("합병 소요시간: %lf\n", result4);
    printf("개선버블 소요시간: %lf\n", result5);

    //////////////////////////////////////////////////////////////////
    // 비교함수 테스트
    /*
    int flag;
    int a = 5;
    int b = 9;
    cout << a << "번 단어: " << eng_list[a].first << "\n" << b <<"번 단어: " << eng_list[b].first << "\n";
    flag = compare(eng_list, a, b);
    cout << flag << "\n";
    */
    //////////////////////////////////////////////////////////////////

    // test_print(eng_list);
    // cout << "맵 크기: " << engdict_map.size() << ", 벡터 크기: " << eng_list.size() << '\n';
    // 언오더드 맵으로 하니까 중복이 싹 사라져서 크기가 거의 1/3이 됐는디? 좋은건가
    // 정렬에는 애매할 것 같아서 걍 벡터기반으로 수정



    return 0;
}




#include <iostream>
#include <cstdio>

using namespace std;


template <class T>
 
void print(T array[], int n) {
	for (int i = 0; i < n; i++) {
		cout << array[i] << '\t'; // 탭만큼 벌려줌
	}
	cout << endl;
}

// 캐릭터 형만 int형으로 변환해서 출력하는 코드
void print(char array[], int n) {
	for (int i = 0; i < n; i++) {
		cout << (int)array[i] << '\t'; 
	}
	cout << endl;
}


int main() {
	int x[] = { 1, 2, 3, 4, 5 };
	double d[5] = { 1.1, 2.2, 3.3, 4.4, 5.5 };
	char c[5] = { 65, 66, 67, 68, 69 };

	print(x, 5);
	print(d, 5);
	print(c, 5); // 템플릿보다 중복을 우선으로 적용하여 65, 66... 으로 출력됨

	return 0;
}
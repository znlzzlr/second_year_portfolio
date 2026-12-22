#include <iostream>
#include <cstdio>
#include <string>
#include <vector>    // 벡터를 사용하기 위해 인클루드
#include <algorithm> // 알고리즘을 사용하기 위해 인클루드
#include <iterator>

using namespace std;

int main() {

	std::vector<std::string> sv; // 네임스페이스가 없으면 어떻게 붙여야 하는지 확인
	std::string name;

	printf("이름을 입력: \n");
	for (int i = 0; i < 5; i++) {
		cout << i + 1 << "번째: ";
		getline(cin, name);
		sv.push_back(name);
	}

	name = sv.at(0); // 0번에 있는 데이터를 리턴
	
	for (int i = 1; i < sv.size(); i++) {
		if (name < sv[i])
			name = sv[i];
	}
	cout << "사전에서 가장 뒤에 나오는 이름: " << name << endl;


	vector<string>::iterator it; // 벡터의 원소를 가르킬 수 있는 포인터 it 선언
	for (it = sv.begin(); it != sv.end(); it++) { // 배열의 첫번째부터 마지막까지 반복하게 만듦
		if (name < *it) // 포인터의 원본값으로 비교
			name = *it;
	}
	cout << "사전에서 가장 뒤에 나오는 이름: " << name << endl;

	sort(sv.begin(), sv.end()); // 비긴부터 엔드까지 정렬

	for (it = sv.begin(); it != sv.end(); it++) { 
		cout << *it << ' ';
	}printf("\n");
	
	return 0;
}
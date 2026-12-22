#include <iostream>
#include <cstdlib>

using namespace std;

int main() {

	int n, sum, average;

	while (true) {
		cout << "합을 입력: ";
		cin >> sum;
		cout << "인원수를 입력: ";
		cin >> n;

		try { // 예외 검출을 위한 try블록
			if (n <= 0)
				throw n; // 예외 상황
			else
				average = sum / n;
		}

		catch (int x) { // 예외가 발생하였을 시 throw를 통해 catch
			cout << "예외가 발생" << endl;
			average = 0;
			continue; // 반복문의 시작으로 다시 보냄
		}

		cout << "평균: " << average << endl;
	}



	return 0;
}
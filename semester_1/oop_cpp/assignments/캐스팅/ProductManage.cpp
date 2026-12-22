#include <iostream>
#include <string>

#include "CompactDisc.h"
#include "Book.h"
#include "ConversationBook.h"
#include "Product.h"
#include "ProductManager.h"

using namespace std;

// 생성자, 소멸자 일단 맥북 그대로 만듦
ProductManager::ProductManager() {
	numberOfProducts = 0;
	productID = 0;
	for (int i = 0; i < 100; i++) {
		p[i] = NULL;
	}
}

ProductManager::~ProductManager() {
	for (int i = 0; i < numberOfProducts; i++) {
		delete p[i];
	}
}

/* 코드 전체에서 cin >> 로 읽는 것과
	getline(cin, string);을 함께 사용하려면,
	cin >> 후에 cin.ignore(); 를 호출하여 cin의 버퍼에서 '\n' 제거해야 한다.
	예를 들면 다음과 같다.
	cin >> choice; 	cin.ignore(); // cin의 버퍼에서 '\n' 제거
*/

void ProductManager::run() {
	cout << "***** 상품 관리 프로그램을 작동합니다 *****" << endl;;
	int menuNo = 0;

	int pType;

	while (menuNo != 3) {
		cout << endl << "상품 추가(1), 모든 상품 조회(2), 끝내기(3) ? ";
		cin >> menuNo;
		cin.ignore(); // cin의 버퍼에서 '\n' 제거

		switch (menuNo) {
		case 1:	// 상품 추가
			if (numberOfProducts >= 100) {
				cout << "더 이상 추가할 수 없습니다." << endl;
				break;
			}
			cout << "상품 종류 책(1), 음악CD(2), 회화책(3) ? ";
			cin >> pType;
			cin.ignore(); // cin의 버퍼에서 '\n' 제거

			if (pType < 1 || pType > 3) {
				cout << "잘못된  상품 종류입니다." << endl;
				break;
			}
			addProduct(pType);
			numberOfProducts++;
			break;
		case 2:	// 모든 상품 조회
			for (int i = 0; i < numberOfProducts; i++) {
				switch (p[i] -> getPType()) {
				case 1: ((Book*)p[i])->printBook(); break;// 다운캐스팅
				case 2: ((CompactDisc*)p[i])->printCompactDisc(); break;// 다운캐스팅
				case 3: ((ConversationBook*)p[i])->printConversationBook(); break;// 다운캐스팅
				}
			}
		case 3:	// 끝내기
			break;
		default:
			cout << "잘못 입력하셨습니다." << endl;
		}
	}
}
void ProductManager::addProduct(int pType) {
	string descript, maker, title, author, albumTitle, artist, language, title2, author2;
	int price, ISBN;

	cout << "상품설명>>";
	getline(cin, descript);

	cout << "생산자>>";
	getline(cin, maker);

	cout << "가격>>";
	cin >> price; cin.ignore(); // cin의 버퍼에서 '\n' 제거

	switch (pType) {
	case 1: // 책
		cout << "제목>>"; getline(cin, title);
		cout << "저자>>"; getline(cin, author);
		cout << "ISBN>>"; cin >> ISBN; cin.ignore();
		
		// 업캐스팅
		p[productID] = new Book(pType, productID, descript, maker, price, ISBN, title, author);
		break;
	case 2: // 음악 CD
		cout << "albumtitle>>"; getline(cin, albumTitle);
		cout << "artist>>"; getline(cin, artist);

		// 업캐스팅
		p[productID] = new CompactDisc(pType, productID, descript, maker, price, albumTitle, artist);
		break;
	case 3: // 회화책
		cout << "제목>>"; getline(cin, title2);
		cout << "저자>>"; getline(cin, author2);
		cout << "ISBN>>"; cin >> ISBN; cin.ignore();
		cout << "언어>>"; getline(cin, language);

		// 업캐스팅
		p[productID] = new ConversationBook(pType, productID, descript, maker, price, ISBN, title2, author2, language);
		break;
	}
	productID++;

}

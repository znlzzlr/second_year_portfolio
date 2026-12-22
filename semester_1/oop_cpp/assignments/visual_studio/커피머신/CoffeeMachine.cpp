#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>
#include <Windows.h>
#include <stdlib.h>
using namespace std;
#include "CoffeeMachine.h"

CoffeeMachine::CoffeeMachine() {
	coffee = 10;
	water = 10;
	sugar = 10;
	systemstart();
}
CoffeeMachine::CoffeeMachine(int c, int w, int s) {
	void setcoffee(int c);
	void setwater(int w);
	void setsugar(int s);
	systemstart();
}
// 생성자 함수들
// 재료 상태들을 설정하고 시스템을 시작시킴

void CoffeeMachine::systemstart() {
	printf("Coffee Machine Starting...\n");
	Sleep(800);
	printf("System Message: 주문이 가능합니다\n");
	show_menu();
	return;
};
// 시스템이 시작했을 때의 안내 메시지, 쇼메뉴 함수를 호출해 주문을 받음

void CoffeeMachine::ame() { // 아메
	coffee--; water -= 2;
	for (int i = 0; i < 5; i++) {
		printf(".");
		Sleep(500);
	} printf("아메리카노 나왔습니다.\n");
	show_stat();
	show_menu();
};
void CoffeeMachine::esp() { // 에스
	coffee--; water--;
	for (int i = 0; i < 5; i++) {
		printf(".");
		Sleep(500);
	} printf("에스프레소 나왔습니다.\n");
	show_stat();
	show_menu();
};
void CoffeeMachine::sug() { // 설탕
	coffee--; water -= 2; sugar--;
	for (int i = 0; i < 5; i++) {
		printf(".");
		Sleep(500);
	} printf("슈가 커피 나왔습니다.\n");
	show_stat();
	show_menu();
};
// 각각 아메리카노, 에스프레소, 슈가커피를 제공하는 함수
// 쇼메뉴 함수에서 입력받은 것에 따라 호출되며
// 제공 후에는 쇼스탯으로 남은 재료들의 상태를 보여주고 쇼메뉴 함수를 다시 호출하여 다시 주문을 받게 함


void CoffeeMachine::show_stat() {
	printf("System Message: 커피머신 상태: 커피 %d, 물 %d, 설탕 %d\n", coffee, water, sugar);
	if (coffee <= 0 || water <= 0 || sugar <= 0) {
		refill();
	}
};
// 재료의 남은 상태를 나타내는 함수
// 재료가 모두 소진되었을 경우 리필 함수를 호출해 재료를 보충한다

void CoffeeMachine::refill() {
	printf("System Message: 3초만 기다려주세요! 재료를 채우고 있습니다\n");
	for (int i = 0; i < 3; i++) {
		printf(".");
		Sleep(1000);
	} printf("\n주문이 가능합니다!\n");
	coffee = 10;
	water = 10;
	sugar = 10;
};
// 재료가 소진되었을 경우 3초동안 주문을 막고
// 재료들을 보충해내는 함수

void CoffeeMachine::show_menu() {
	int input = 0;
	printf("--- Menu ---\n");
	printf("1. Americano\n2. Espresso\n3. sugar Coffee\n4. Exit\n");
	printf("메뉴를 선택하세요: ");
	scanf("%d", &input);

	switch (input) {
	case 1:ame(); break;
	case 2:esp(); break;
	case 3:sug(); break;
	case 4:exit_system(); break;
	}
};
// 메뉴판을 제공하며 주문을 받고 주문에 따라 상응하는 메뉴를 제공하는 함수
// 커피를 만드는 함수는 마지막에 이 함수를 호출함

void CoffeeMachine::exit_system() {
	printf("System Message: 판매를 종료합니다!\n");
	exit(0);
};
// 쇼메뉴에서 4를 입력받았을 때 호출되는 함수
// 함수를 종료하는 역할

void CoffeeMachine::setcoffee(int c) {
	CoffeeMachine::coffee = c;
};
void CoffeeMachine::setwater(int w) {
	CoffeeMachine::water = w;
};
void CoffeeMachine::setsugar(int s) {
	CoffeeMachine::sugar = s;
};
// 외부에서 클래스 내부 변수를 조정하기 위한 함수였으나
// 외부에서 변수에 접근할 필요가 없어서 생성자 함수에서만 사용되고있음

/*
int CoffeeMachine::getcoffee(int c) {
	return coffee;
};
int CoffeeMachine::getwater(int w) {
	return water;
};
int CoffeeMachine::getsugar(int s) {
	return sugar;
};
외부에서 클래스 내부 변수에 접근하기 위한 함수였으나
아예 쓸 일이 없었다
*/
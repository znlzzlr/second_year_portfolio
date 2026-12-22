#ifndef COFFEEMACHINE_H
#define COFFEEMACHINE_H


class CoffeeMachine {
	int coffee, water, sugar;

public:
	void ame(); // 아메
	void esp(); // 에스
	void sug(); // 설탕


	void systemstart();
	void show_stat();
	void refill();
	void show_menu();

	void exit_system();

	void setcoffee(int c); // 재료변수 수정을 위한 변수 (생성자에서 한번만 써서 없어도 되긴 할 것 같은데 스읍)
	void setwater(int w);
	void setsugar(int s);
	/*
		int getcoffee(int c); // 재료에 접근하기 위한 함수
		int getwater(int w);
		int getsugar(int s);
	*/
	CoffeeMachine();
	CoffeeMachine(int c, int w, int s);
	//~CoffieMachine();
	// 너무 많은 것 같은데 이거 맞나;;
};
#endif
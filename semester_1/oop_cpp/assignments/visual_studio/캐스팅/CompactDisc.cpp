#include <iostream>
#include <string>
#include "CompactDisc.h"
using namespace std;


CompactDisc::CompactDisc(int pType, int pID, string descript, string maker, int price, string albumTitle, string artist) : Product(pType, pID, descript, maker, price) {
	this -> albumTitle = albumTitle;
	this -> artist = artist;
}
void CompactDisc::printCompactDisc() {
	printProduct();
	cout << "앨범 타이틀: " << albumTitle << endl;
	cout << "아티스트: " << artist << endl;
}
#pragma once
#ifndef ProductManager_h
#define ProductManager_h

#include <string>

#include "Product.h"

using namespace std;

class ProductManager{
	//int nextId;
	int numberOfProducts;
	Product* p[100];
	int productID;
	//int desc;
public:
	ProductManager();
	~ProductManager();

	void run();
	void addProduct(int pType);
};

#endif
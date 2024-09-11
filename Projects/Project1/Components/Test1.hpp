#pragma once
#include <iostream>
#include "Bridge.hpp"

enum EnumA{
	A, B, C, D
};

struct Test1 {
	
	int a = 5;
	
	int* ab;
	
	std::shared_ptr<int> ptr = std::make_shared<int>(5);
	
	EnumA lol {EnumA::B};
};
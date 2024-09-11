#pragma once
#include <iostream>
#include "Bridge.hpp"

enum EnumB{
	A1, B1, C1, D1
};

struct Test3 {
	
	int a = 5;
	
	EnumB lol {EnumB::B1};
};
#pragma once
#include <iostream>
#include "Test1_gen.hpp"

COMPONENT
class Test1 : public Component {
	
	PROPERTY int a{0};
	PROPERTY float b{55.f};
	PROPERTY float c{55.f};
	PROPERTY float d{55.f};
	PROPERTY float e{55.f};
	
public:
	virtual size_t GetHash() { return typeid(Test1).hash_code(); }
	HPP_BODY;
};
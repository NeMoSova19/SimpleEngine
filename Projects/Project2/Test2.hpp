#pragma once
#include "Test2_gen.hpp"

COMPONENT
class Test2 : public Component {
	PROPERTY
		float b;

public:
	virtual size_t GetHash() { return typeid(Test2).hash_code(); }
	HPP_BODY;
};
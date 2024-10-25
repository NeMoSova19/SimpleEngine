#include <iostream>
#define __MY_LINE__ -1
//#define __CLASS_NAME__ ""
//#define __CLASS_VAR__ _none_
//#define __CLASS_LINE__ -1

struct AbbsClass{
	std::string name{__CLASS_NAME__};
	int64_t line{ __CLASS_LINE__ };
	void Do(){
		std::cout << __CLASS_NAME__ << '\n';
		std::cout << __CLASS_LINE__ << '\n';
		int __CLASS_VAR__ = 5;
		std::cout << __CLASS_VAR__ << '\n';
	}
};

int main(){
	std::cout << __MY_LINE__ << '\n';
	std::cout << __MY_LINE__ << '\n';
	std::cout << __MY_LINE__ << '\n';
	std::cout << __MY_LINE__ << '\n';
	std::cout << __CLASS_NAME__ << '\n';
	std::cout << __MY_LINE__ << '\n';
	return 0;
}
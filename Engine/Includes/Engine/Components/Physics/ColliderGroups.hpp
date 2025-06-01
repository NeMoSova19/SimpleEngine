#pragma once
#include <Engine/Serialization/Serialization.hpp>

#include <unordered_set>
#include <unordered_map>
#include <string>
#include <memory>



struct ColliderGroup : SharedObject_ {

	std::string name;

	// Black - исключение (не сталкиваются) 
	// White - не исключение (сталкиваются) 
	bool isBlackList{ false };
	std::unordered_set<std::string> list;

	static inline std::unordered_map<std::string, std::shared_ptr<ColliderGroup>> groupsList;

	static void CreateNewGroup(std::string name);

	static std::shared_ptr<ColliderGroup> GetDefault();

private:

	ColliderGroup(std::string name);
	static void inspectorViewPtr(Type& var, std::string name, size_t id);

	CLASSREGISTER1(ColliderGroup)
		type->inspectorViewPtr = inspectorViewPtr;
    CLASSREGISTER2(ColliderGroup)


};



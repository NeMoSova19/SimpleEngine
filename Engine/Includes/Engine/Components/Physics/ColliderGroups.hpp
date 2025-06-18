#pragma once
#include <Engine/Serialization/Serialization.hpp>
#include <Engine/Scene/Scene.hpp>

#include <unordered_set>
#include <unordered_map>
#include <string>
#include <memory>



struct ColliderGroup : SharedObject_ {

	bool IsWhiteList() const;

	void IsWhiteList(bool flag);

	const std::string& GetName() const;

	const std::unordered_set<std::string>& GetList() const;

	static std::shared_ptr<ColliderGroup> GetDefault();

	const std::unordered_map<std::string, std::shared_ptr<ColliderGroup>>& GetGroupsList() const;

	static bool CreateNewGroup(std::string name);

	//void SetName(std::string);

	bool Insert(std::string);

	bool Erase(std::string);

	//bool DeleteGroup()

private:
	// Black - исключение (не сталкиваются) 
	// White - не исключение (сталкиваются) 
	bool isWhiteList{ false };

	std::string name;

	std::unordered_set<std::string> list;

	static inline std::unordered_map<std::string, std::shared_ptr<ColliderGroup>> groupsList;

	ColliderGroup(std::string name);
	static void inspectorViewPtr(Type& var, std::string name, size_t id);

	static void OnLoadData(Json data);
	static Json OnSaveData();

	CLASSREGISTER1(ColliderGroup)
		PATHFORCOMPONENT("Physics/")
		type->inspectorViewPtr = inspectorViewPtr;
	Scene::onLoadAditions["ColliderGroup"] = OnLoadData;
	Scene::onSaveAditions["ColliderGroup"] = OnSaveData;
    CLASSREGISTER2(ColliderGroup)


};



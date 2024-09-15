#pragma once
#include <map>
#include <vector>
#include <string>
#include <functional>
#include <Engine/Settings.hpp>
#include <iostream>

struct Transform;
struct Component;

struct VISUALIZER_DLL GameObject
{
	GameObject(const GameObject&) = delete;
	GameObject& operator=(const GameObject&) = delete;


	std::shared_ptr<Transform> transform;
	

	static GameObject* GetRoot() { return _Root; }
	static GameObject& Create() {
		return *(new GameObject);
	}
	static GameObject& Create(std::wstring objectName) {
		return *(new GameObject(objectName));
	}
	GameObject& CreateChild() {
		return *(new GameObject(this));
	}
	GameObject& CreateChild(std::wstring objectName) {
		return *(new GameObject(this, objectName));
	}




	void Delete();
	void DeleteChildrens();




	void SetActive(bool);
	bool GetActive();
	std::wstring GetName() { return this->name; }
	void SetName(std::wstring name) { this->name = name; }
	GameObject* GetParent() const { return parent; }
	std::vector<GameObject*>& GetChildrens() { return children; }




	void UnParent()
	{
		if (parent)
		{
			for (size_t i = 0; i < parent->children.size(); i++)
			{
				if (parent->children[i] == this)
				{
					parent->children.erase(parent->children.begin() + i);
					break;
				}
			}
		}
		parent = nullptr;
	}
	void SetParent(GameObject* go)
	{
		if (!go) return;

		UnParent();

		parent = go;
		parent->children.push_back(this);
	}
	void SetParent(GameObject& go)
	{
		SetParent(&go);
	}
	void SetChildren(GameObject* go)
	{
		if (!go) return;

		go->SetParent(this);
	}
	void SetChildren(GameObject& go)
	{
		SetChildren(&go);
	}




	static void PrintHierarchy(int depth = 0, GameObject* go = _Root) {
		for (int i = 0; i < depth; ++i)
			std::cout << "  ";
		std::wcout << L"- " << go->name << '\n';
		for (const auto& child : go->children) {
			PrintHierarchy(depth + 1, child);
		}
	}
	//static GameObject& Copy(GameObject* const go);




	std::shared_ptr<Component>				AddComponent(size_t hash);
	template<class T> std::shared_ptr<T>	AddComponent() {
		return std::dynamic_pointer_cast<T>(AddComponent(std::make_shared<T>(), typeid(T).hash_code()));
	}




	bool					HasComponent(size_t hash);
	template<class T> bool	HasComponent() {
		//if (!this) {													// !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!1
		//	throw std::exception("HasComponent<T>: using an uninitialized object");
		//}
		size_t hash = typeid(T).hash_code();
		return components.contains(hash);
	}




	std::shared_ptr<Component>				GetComponent(size_t hash);
	template<class T> std::shared_ptr<T>	GetComponent() {
		//if (!this) {
		//	throw std::exception("GetComponent<T>: using an uninitialized object");
		//}
		size_t hash = typeid(T).hash_code();
		if (!components.contains(hash)) {
			throw std::exception("GetComponent<T>: component not found");
			return nullptr;
		}

		return std::dynamic_pointer_cast<T>(components[hash]);
	}
	std::vector<std::shared_ptr<Component>>	GetComponents();
	const std::map<size_t, std::shared_ptr<Component>>& GetComponentsRef();




	void DeleteComponent(std::shared_ptr<Component> comp);
	void DeleteComponent(size_t hash);




	std::vector<size_t> DeleteComponents();
	void RestoreComponents(std::vector<size_t>);




	static GameObject* FindByName(std::wstring name);




private:
	bool isActive{ true };
	std::wstring name{ L"GameObject" };




	static GameObject* _Root;
	GameObject* parent{ nullptr };
	std::vector<GameObject*> children;
	std::map<size_t, std::shared_ptr<Component>> components;




	GameObject(GameObject* _parent, const std::wstring& objectName);
	GameObject(GameObject* _parent);




	GameObject(const std::wstring& objectName);
	GameObject();




	virtual ~GameObject() = default;

	static void DeleteR(GameObject*);

	std::shared_ptr<Component> AddComponent(std::shared_ptr<Component> comp, size_t hash);
	
	static bool RecursiveFind(GameObject*&, GameObject*, std::wstring);
	//static bool RecursiveFind(GameObject*, std::wstring);
};
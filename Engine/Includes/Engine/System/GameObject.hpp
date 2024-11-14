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

	GameObject(std::wstring name = L"GameObject");
	virtual ~GameObject();

	static std::shared_ptr<GameObject> Create(std::wstring name = L"GameObject");
	static std::shared_ptr<GameObject> Create(std::string name);
	/*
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
	*/

	void UnParent();
	void SetParent(std::shared_ptr<GameObject> newParentLock);
	void MoveInParentAfter(std::shared_ptr<GameObject> after);
	void SetParent(std::weak_ptr<GameObject> newParentWeak);
	std::weak_ptr<GameObject> GetParent() const { return parent; }
	std::shared_ptr<GameObject> GetParentLock() const { return parent.lock(); }
	bool HasParent() const { return !parent.expired(); }

	/*
	void SetChildren(std::shared_ptr<GameObject> go)
	{
		if (!go) return;

		go->SetParent(this);
	}
	void SetChildren(GameObject& go)
	{
		SetChildren(&go);
	}
	*/

	void Delete();
	void DeleteChildren();
	static void DestroyAll();

	static void PrintHierarchy(int depth = 0, std::shared_ptr<GameObject> go = _Root);

	std::shared_ptr<GameObject> GetSharedPtr();
	static std::shared_ptr<GameObject> GetRoot();

	///////////////////////////////////////////////

	//std::shared_ptr<Component>				AddComponent(size_t hash);
	template<class T> std::shared_ptr<T>	AddComponent() {
		return std::dynamic_pointer_cast<T>(AddComponent(std::make_shared<T>(), typeid(T).hash_code()));
	}


	bool					HasComponent(size_t hash);
	template<class T> bool	HasComponent() {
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


	//std::vector<size_t> DeleteComponents();
	//void RestoreComponents(std::vector<size_t>);


	static std::shared_ptr<GameObject> FindByName(std::wstring name);

	///////////////////////////////////////////////
private:
public:
	static void Init();

	std::shared_ptr<Transform> transform;
	std::wstring name{ L"GameObject" };
	static inline std::shared_ptr<GameObject> _Root{};
	std::weak_ptr<GameObject> parent;
	std::vector<std::shared_ptr<GameObject>> children;
	std::size_t childrenCount{ 0 };

	void SetActive(bool);
	bool GetActive();
	std::wstring GetName() { return this->name; }
	std::string GetName1() { return std::string{ this->name.begin(), this->name.end() }; }
	void SetName(std::wstring name) { this->name = name; }
	
	std::vector<std::shared_ptr<GameObject>>& GetChildren() { return children; }
	static inline bool programStarted{ false };


private:
	bool isActive{ true };
	std::map<size_t, std::shared_ptr<Component>> components;

	static void DeleteR(std::shared_ptr<GameObject>);

	std::shared_ptr<Component> AddComponent(std::shared_ptr<Component> comp, size_t hash);

	static bool RecursiveFind(std::shared_ptr<GameObject>&, std::shared_ptr<GameObject>, std::wstring);
	//static bool RecursiveFind(std::shared_ptr<GameObject>, std::wstring);
	
	bool RecursiveFind(std::shared_ptr<GameObject>& find, std::shared_ptr<GameObject> from = std::shared_ptr<GameObject>());
};

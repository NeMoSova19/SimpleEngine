#include <Engine/Components/2D/Transform.hpp>
#include <Engine/System/GameObject.hpp>
#include <Engine/System/Component.hpp>
#include <Engine/Events/Events.hpp>


GameObject::GameObject(GameObject* _parent, const std::wstring& objectName) 
	: name(objectName)
{
	SetParent(_parent); 
	transform = AddComponent<Transform>(); 
}
GameObject::GameObject(GameObject* _parent) 
{ 
	SetParent(_parent); 
	transform = AddComponent<Transform>(); 
}


GameObject::GameObject(const std::wstring& objectName) 
	: name(objectName) 
{
	SetParent(_Root); 
	transform = AddComponent<Transform>(); 
}

GameObject::GameObject() 
{ 
	SetParent(_Root); 
	transform = AddComponent<Transform>(); 
}


void GameObject::SetActive(bool b)
{
	if (isActive == b) return;
	isActive = b;
	//IEventOnEditable::CallOnEditableChildren(this);
}

bool GameObject::GetActive()
{
	return isActive;
}


void GameObject::Delete()
{
	DeleteChildrens();
	
	for (auto& u : components) {
		u.second->OnDelete();
	}

	components.clear();

	delete this;
}
void GameObject::DeleteR(GameObject* go)
{
	for (auto& u : go->children) {
		DeleteR(u);
	}

	for (auto& u : go->components) {
		u.second->OnDelete();
	}
	go->components.clear();

	delete go;
}
void GameObject::DeleteChildrens()
{
	for (auto& u : children) {
		DeleteR(u);
	}
	children.clear();
}


std::shared_ptr<Component> GameObject::AddComponent(size_t hash)
{
	if (!this)
	{
		throw std::exception("AddComponent: using an uninitialized object");
	}

	if (components.contains(hash)) 
	{
		return components[hash];
	}

	//std::cout << GetClassDataf(hash).name << '\n';

	auto comp = components[hash] = std::dynamic_pointer_cast<Component>(Bridge::componentTable[hash].get());
	comp->gameObject = this;
	//IEvent::Init();
	//comp->OnCreate();
	//comp->OnPostCreate();
	return comp;
}
std::shared_ptr<Component> GameObject::AddComponent(std::shared_ptr<Component> comp, size_t hash)
{
	if (!this)
	{
		throw std::exception("AddComponent: using an uninitialized object");
	}

	if (components.contains(hash))
	{
		return components[hash];
	}

	components[hash] = comp;
	comp->gameObject = this;
	//IEvent::Init();
	//comp->OnCreate();
	//comp->OnPostCreate();
	return components[hash];
}


bool GameObject::HasComponent(size_t hash)
{
	if (!this) {
		throw std::exception("HasComponent: using an uninitialized object");
	}
	return components.contains(hash);
}


std::shared_ptr<Component> GameObject::GetComponent(size_t hash)
{
	if (!this) {
		throw std::exception("GetComponent: using an uninitialized object");
	}
	if (!components.contains(hash)) {
		throw std::exception("GetComponent: component not found");
		return nullptr;
	}
	return components[hash];
}
std::vector<std::shared_ptr<Component>> GameObject::GetComponents()
{
	std::vector<std::shared_ptr<Component>> comp;
	comp.reserve(components.size());
	for (auto i : components) {
		comp.push_back(i.second);
	}
	return comp;
}

const std::map<size_t, std::shared_ptr<Component>>& GameObject::GetComponentsRef()
{
	return components;
}


void GameObject::DeleteComponent(std::shared_ptr<Component> comp)
{
	components.erase(std::dynamic_pointer_cast<BasicClass>(comp)->GetHash());
	comp->OnDelete();
}


void GameObject::DeleteComponent(size_t hash)
{
	if (!components.contains(hash)) return;
	components[hash]->OnDelete();
	components.erase(hash);
}


std::vector<size_t> GameObject::DeleteComponents()
{
	std::vector<size_t> c;
	for (auto& u : components) {
		if (u.first == transform->GetHash()) continue;
		c.push_back(u.first);
		u.second->OnDelete();
	}
	components.clear();
	components[transform->GetHash()] = transform;
	return c;
}
void GameObject::RestoreComponents(std::vector<size_t> c)
{
	for (auto u : c) {
		AddComponent(u);
	}
}


GameObject* GameObject::FindByName(std::wstring name)
{
	GameObject* find{nullptr};
	if (RecursiveFind(find, _Root, name))
		return find;
	return nullptr;
}

bool GameObject::RecursiveFind(GameObject*& _find, GameObject* _now, std::wstring _name)
{
	if (_now->name == _name) {
		_find = _now;
		return true;
	}

	for (auto i : _now->GetChildrens()) {
		if (RecursiveFind(_find, i, _name)) return true;
	}

	return false;
}


GameObject* GameObject::_Root = new GameObject(L"__Root_GameObject__");
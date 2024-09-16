#include <Engine/Components/2D/Transform.hpp>
#include <Engine/System/GameObject.hpp>
#include <Engine/System/Component.hpp>
#include <Engine/Events/Events.hpp>
#include <Engine/System/Logger.hpp>




GameObject::GameObject(std::wstring name) : name(name) {
	Logger::LogDbg(name + L" created");
	if (_Root) {
		parent = _Root;
		_Root->children.emplace_back(this);
	}
}
GameObject::~GameObject() {
	Logger::LogDbg(name + L" destroyed");
}

std::shared_ptr<GameObject> GameObject::Create(std::wstring name) {
	auto go = new GameObject(name);
	go->transform = go->AddComponent<Transform>();
	return go->GetSharedPtr();
}

void GameObject::SetParent(std::shared_ptr<GameObject> newParentLock) {
	if (parent.expired()) return;

	bool found = RecursiveFind(newParentLock);
	if (found && newParentLock->parent.expired()) return; // если found = true - newParentLock->parent всегда существует
	// если found = false - newParentLock->parent все равно нигде не используется
	// вывод: проверка излишняя
	auto parentLock = parent.lock();

	if (parentLock == newParentLock) return;

	std::shared_ptr<GameObject> newChildLock;

	for (size_t i = 0; i < parentLock->children.size(); i++) {
		if (parentLock->children[i].get() == this) {
			newChildLock = parentLock->children[i];
			parentLock->children.erase(parentLock->children.begin() + i);
			break;
		}
	}

	if (found) {
		auto newParentParentLock = newParentLock->parent.lock();

		for (size_t i = 0; i < newParentParentLock->children.size(); i++) {
			if (newParentParentLock->children[i] == newParentLock) {
				newParentParentLock->children.erase(newParentParentLock->children.begin() + i);
				break;
			}
		}
	}

	newChildLock->parent = newParentLock;
	newParentLock->children.emplace_back(newChildLock);

	if (found) {
		newParentLock->parent = parentLock;
		parentLock->children.emplace_back(newParentLock);
	}

}
void GameObject::SetParent(std::weak_ptr<GameObject> newParentWeak) {
	if (newParentWeak.expired()) return;

	SetParent(newParentWeak.lock());
}
void GameObject::UnParent() {
	SetParent(_Root);
}

void GameObject::Delete() {
	std::shared_ptr<GameObject> me;
	if (parent.expired()) return;

	{
		auto parentLock = parent.lock();

		for (size_t i = 0; i < parentLock->children.size(); i++) {
			if (parentLock->children[i].get() == this) {
				me = parentLock->children[i];
				parentLock->children.erase(parentLock->children.begin() + i);
				break;
			}
		}
	}
}

void GameObject::PrintHierarchy(int depth, std::shared_ptr<GameObject> go) {
	for (int i = 0; i < depth; ++i)
		std::cout << "  ";
	std::wcout << L"- " << go->name << '\n';
	for (const auto& child : go->children) {
		PrintHierarchy(depth + 1, child);
	}
}

std::shared_ptr<GameObject> GameObject::GetSharedPtr() {
	if (parent.expired()) return _Root;
	for (auto& u : parent.lock()->children) {
		if (u.get() == this) return u;
	}
	return nullptr;
}

std::shared_ptr<GameObject> GameObject::GetRoot() { 
	return _Root; 
}

bool GameObject::RecursiveFind(std::shared_ptr<GameObject>& find, std::shared_ptr<GameObject> from) {
	if (!from) {
		for (auto& u : children) {
			if (u == find) return true;
			if (RecursiveFind(find, u)) return true;
		}
		return false;
	}

	for (auto& u : from->children) {
		if (u == find) return true;
		if (RecursiveFind(find, u)) return true;
	}

	return false;
}

std::shared_ptr<GameObject> GameObject::_Root_Init_()
{
	auto go = std::make_shared<GameObject>(L"__Root_GameObject__");
	go->transform = go->AddComponent<Transform>();
	return go;
}



////////////////////////////////////////////////////////////////////////////////////////






























//
//GameObject::GameObject(std::shared_ptr<GameObject> _parent, const std::wstring& objectName) 
//	: name(objectName)
//{
//	SetParent(_parent); 
//	transform = AddComponent<Transform>(); 
//}
//GameObject::GameObject(std::shared_ptr<GameObject> _parent) 
//{ 
//	SetParent(_parent); 
//	transform = AddComponent<Transform>(); 
//}
//
//
//GameObject::GameObject(const std::wstring& objectName) 
//	: name(objectName) 
//{
//	SetParent(_Root); 
//	transform = AddComponent<Transform>(); 
//}
//
//GameObject::GameObject() 
//{ 
//	SetParent(_Root); 
//	transform = AddComponent<Transform>(); 
//}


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


//void GameObject::Delete()
//{
//	DeleteChildrens();
//	
//	for (auto& u : components) {
//		u.second->OnDelete();
//	}
//
//	components.clear();
//
//	delete this;
//}
//void GameObject::DeleteR(std::shared_ptr<GameObject> go)
//{
//	for (auto& u : go->children) {
//		DeleteR(u);
//	}
//
//	for (auto& u : go->components) {
//		u.second->OnDelete();
//	}
//	go->components.clear();
//
//	delete go;
//}
//void GameObject::DeleteChildrens()
//{
//	for (auto& u : children) {
//		DeleteR(u);
//	}
//	children.clear();
//}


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
	comp->gameObject = GetSharedPtr();
	comp->OnCreate();
	comp->OnPostCreate();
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
	comp->gameObject = GetSharedPtr();
	comp->OnCreate();
	comp->OnPostCreate();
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


std::shared_ptr<GameObject> GameObject::FindByName(std::wstring name)
{
	std::shared_ptr<GameObject> find;
	if (RecursiveFind(find, _Root, name))
		return find;
	return nullptr;
}

bool GameObject::RecursiveFind(std::shared_ptr<GameObject>& _find, std::shared_ptr<GameObject> _now, std::wstring _name)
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



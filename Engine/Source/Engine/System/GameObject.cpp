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
		_Root->childrenCount++;
	}
}

GameObject::~GameObject() {
	for (auto comp : components) {
		comp.second->OnDestroy();
	}
	components.clear();
	transform.reset();

	Logger::LogDbg(name + L" destroyed");
}

std::shared_ptr<GameObject> GameObject::Create(std::wstring name) {
	auto go = new GameObject(name);
	go->transform = go->AddComponent<Transform>();
	return go->GetSharedPtr();
}
std::shared_ptr<GameObject> GameObject::Create(std::string name) {
	auto go = new GameObject(std::wstring(name.begin(), name.end()));
	go->transform = go->AddComponent<Transform>();
	return go->GetSharedPtr();
}

void GameObject::SetParent(std::shared_ptr<GameObject> newParentLock) {
	if (parent.expired()) return;

	bool found = RecursiveFind(newParentLock);
	if (found && newParentLock->parent.expired()) return; // если found = true - newParentLock->parent всегда существует
	// если found = false - newParentLock->parent все равно нигде не используетс€
	// вывод: проверка излишн€€
	auto parentLock = parent.lock();

	if (parentLock == newParentLock) return;

	std::shared_ptr<GameObject> newChildLock;

	for (size_t i = 0; i < parentLock->children.size(); i++) {
		if (parentLock->children[i].get() == this) {
			newChildLock = parentLock->children[i];
			parentLock->children.erase(parentLock->children.begin() + i);

			parentLock->childrenCount -= 1 + this->childrenCount;
			break;
		}
	}

	if (found) {
		auto newParentParentLock = newParentLock->parent.lock();

		for (size_t i = 0; i < newParentParentLock->children.size(); i++) {
			if (newParentParentLock->children[i] == newParentLock) {
				newParentParentLock->children.erase(newParentParentLock->children.begin() + i);

				newParentParentLock->childrenCount -= 1 + newParentLock->childrenCount;
				break;
			}
		}
	}

	newChildLock->parent = newParentLock;
	newParentLock->children.emplace_back(newChildLock);
	newParentLock->childrenCount += 1 + newChildLock->childrenCount;

	if (found) {
		newParentLock->parent = parentLock;
		parentLock->children.emplace_back(newParentLock);
		parentLock->childrenCount += 1 + newParentLock->childrenCount;
	}

}
void GameObject::MoveInParentAfter(std::shared_ptr<GameObject> after) {
	if (parent.expired()) return;

	auto parentLock = parent.lock();

	size_t mypos = size_t(-1);
	for (size_t i = 0; i < parentLock->children.size(); i++) {
		if (parentLock->children[i].get() == this) {
			mypos = i;
			break;
		}
	}
	if (mypos == size_t(-1)) return;
	auto save = parentLock->children[mypos];
	parentLock->children.erase(parentLock->children.begin() + mypos);

	size_t pos = size_t(-1);
	for (size_t i = 0; i < parentLock->children.size(); i++) {
		if (parentLock->children[i] == after) {
			pos = i;
			break;
		}
	}

	if (pos == size_t(-1)) {
		parentLock->children.push_back(save);
		return;
	}

	parentLock->children.insert(parentLock->children.begin() + pos + 1, save);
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

void GameObject::DeleteChildren()
{
	children.clear();
}

void GameObject::DestroyAll()
{
	_Root.reset();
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

void GameObject::Init()
{
	auto go = std::make_shared<GameObject>(L"__Root_GameObject__");
	go->transform = go->AddComponent<Transform>();
	_Root = go;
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
//		u.second->OnDestroy();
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
//		u.second->OnDestroy();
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


//std::shared_ptr<Component> GameObject::AddComponent(size_t hash)
//{
//	if (components.contains(hash)) 
//	{
//		return components[hash];
//	}
//
//	auto comp = components[hash] = std::dynamic_pointer_cast<Component>(Bridge::componentTable[hash].get());
//	comp->gameObject = GetSharedPtr();
//	comp->Awake();
//	if (programStarted)
//		comp->Start();
//
//	return comp;
//}
std::shared_ptr<Component> GameObject::AddComponent(std::shared_ptr<Component> comp, size_t hash)
{
	if (components.contains(hash))
	{
		return components[hash];
	}

	components[hash] = comp;
	comp->gameObject = GetSharedPtr();
	comp->Awake();
	if (programStarted)
		comp->Start();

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


void GameObject::DeleteComponent(std::shared_ptr<Component> comp) // не логична€ функци€
{
	components.erase(std::dynamic_pointer_cast<Object>(comp)->GetHashCode());
	comp->OnDestroy();
}


void GameObject::DeleteComponent(size_t hash) // логична€ функци€
{
	if (!components.contains(hash)) return;
	components[hash]->OnDestroy();
	components.erase(hash);
}

// не требуютс€
//std::vector<size_t> GameObject::DeleteComponents()
//{
//	std::vector<size_t> c;
//	for (auto& u : components) {
//		if (u.first == transform->GetHash()) continue;
//		c.push_back(u.first);
//		u.second->OnDestroy();
//	}
//	components.clear();
//	components[transform->GetHash()] = transform;
//	return c;
//}
//void GameObject::RestoreComponents(std::vector<size_t> c)
//{
//	for (auto u : c) {
//		AddComponent(u);
//	}
//}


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

	for (auto i : _now->GetChildren()) {
		if (RecursiveFind(_find, i, _name)) return true;
	}

	return false;
}



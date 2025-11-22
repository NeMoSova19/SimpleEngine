#include <Engine/Core/Transform2D.hpp>
#include <Engine/Core/Transform3D.hpp>
#include <Engine/Scene/SceneManager.hpp>
#include <Engine/Core/GameObject.hpp>
#include <Engine/Core/Component.hpp>
#include <Engine/Events/Events.hpp>
#include <Engine/Debug/Logger.hpp>
#include <Engine/Core/UniqueID.hpp>




GameObject::GameObject(Text _name) : name(GetValidName(_name)) {
	Logger::LogDbg(name + " created");
	instances[GetUUID()] = this;
	names.insert(name);
}

GameObject::~GameObject() {
	for (auto& u : children) {
		u.reset();
	}

	for (auto comp : components) {
		comp.second->OnDestroy();
	}
	transform.reset();

	instances.erase(GetUUID());
	names.erase(name);
	Logger::LogDbg(name + " destroyed");
}

std::shared_ptr<GameObject> GameObject::Create(Text const& name) {
	auto go = std::make_shared<GameObject>(name);
	auto root = GetRoot();
	if (root) {
		go->parent = root;
		root->children.push_back(go);
		//root->childrenCount++;
	}
	go->transform = std::make_unique<Transform2D>();
	go->transform->gameObject = go;
	return go;
}

std::shared_ptr<GameObject> GameObject::Create3D(Text const& name)
{
	auto go = std::make_shared<GameObject>(name);
	auto root = GetRoot();
	if (root) {
		go->parent = root;
		root->children.push_back(go);
		//root->childrenCount++;
	}
	go->transform = std::make_unique<Transform3D>();
	go->transform->gameObject = go;
	return go;
}

std::shared_ptr<GameObject> GameObject::CreateRoot(Text const& name)
{
	auto go = std::make_shared<GameObject>(name);
	go->transform = std::make_unique<Transform2D>();
	go->transform->gameObject = go;
	//go->transform->SetSize(0);
	//Logger::LogDbg("Root {} created", name.string());
	return go;
}

std::shared_ptr<GameObject> GameObject::CreateOnParent(Text const& name, std::shared_ptr<GameObject> parent)
{
	auto go = std::make_shared<GameObject>(name);
	auto root = parent ? parent : GetRoot();
	if (root) {
		go->parent = root;
		root->children.push_back(go);
		//root->childrenCount++;
	}
	go->transform = std::make_unique<Transform2D>();
	go->transform->gameObject = go;
	return go;
}

std::shared_ptr<GameObject> GameObject::CreateOnParent3D(Text const& name, std::shared_ptr<GameObject> parent)
{
	auto go = std::make_shared<GameObject>(name);
	auto root = parent ? parent : GetRoot();
	if (root) {
		go->parent = root;
		root->children.push_back(go);
		//root->childrenCount++;
	}
	go->transform = std::make_unique<Transform3D>();
	go->transform->gameObject = go;
	return go;
}

std::shared_ptr<GameObject> GameObject::CreateOnParentWithPos(Text const& name, std::shared_ptr<GameObject> parent, size_t pos)
{
	auto go = std::make_shared<GameObject>(name);
	auto root = parent ? parent : GetRoot();
	if (root) {
		go->parent = root;
		pos = std::min(pos, root->children.size());
		auto it = std::next(root->children.begin(), pos);
		root->children.insert(it, go);
	}
	go->transform = std::make_unique<Transform2D>();
	go->transform->gameObject = go;
	return go;
}

std::shared_ptr<GameObject> GameObject::CreateOnParent3DWithPos(Text const& name, std::shared_ptr<GameObject> parent, size_t pos)
{
	auto go = std::make_shared<GameObject>(name);
	auto root = parent ? parent : GetRoot();
	if (root) {
		go->parent = root;
		pos = std::min(pos, root->children.size());
		auto it = std::next(root->children.begin(), pos);
		root->children.insert(it, go);
	}
	go->transform = std::make_unique<Transform3D>();
	go->transform->gameObject = go;
	return go;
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

	for (auto it = parentLock->children.begin(); it != parentLock->children.end(); it++) {
		if (it->get() == this) {
			newChildLock = *it;
			parentLock->children.erase(it);
	
			//RecursiveUpdateCounters(parentLock, - 1 - this->childrenCount);
			break;
		}
	}

	if (found) {
		auto newParentParentLock = newParentLock->parent.lock();

		for (auto it = newParentParentLock->children.begin(); it != newParentParentLock->children.end(); it++) {
			if (*it == newParentLock) {
				newParentParentLock->children.erase(it);
				//RecursiveUpdateCounters(newParentParentLock, - 1 - newParentLock->childrenCount);
				//newParentParentLock->childrenCount -= 1 + newParentLock->childrenCount;
				break;
			}
		}
	}

	newChildLock->parent = newParentLock;
	newParentLock->children.emplace_back(newChildLock);
	//RecursiveUpdateCounters(newParentLock, 1 + newChildLock->childrenCount);
	//newParentLock->childrenCount += 1 + newChildLock->childrenCount;

	if (found) {
		newParentLock->parent = parentLock;
		parentLock->children.emplace_back(newParentLock);
		//RecursiveUpdateCounters(parentLock, 1 + newParentLock->childrenCount);
		//parentLock->childrenCount += 1 + newParentLock->childrenCount;
	}

}
void GameObject::SetNewPositionInParent(size_t pos)
{
	if (parent.expired()) return;
	
	auto parentLock = parent.lock();
	
	if (parentLock->children.size() < 2) return;
	
	if (pos >= parentLock->children.size()) pos = parentLock->children.size() - 1;
	
	std::shared_ptr<GameObject> me;
	
	for (auto it = parentLock->children.begin(); it != parentLock->children.end(); it++) {
		if (it->get() == this) {
			me = *it;
			parentLock->children.erase(it);
			
			break;
		}
	}
	
	auto it = std::next(parentLock->children.begin(), pos);
	
	parentLock->children.insert(it, me);
}

size_t GameObject::GetPositionInParent() const
{
	if (parent.expired()) return 0;

	auto parentLock = parent.lock();

	size_t i = 0;
	for (auto it = parentLock->children.begin(); it != parentLock->children.end(); it++, i++) {
		if (it->get() == this) {
			return i;
		}
	}
	return i;
}


void GameObject::SetParent(std::weak_ptr<GameObject> newParentWeak) {
	if (newParentWeak.expired()) return;

	SetParent(newParentWeak.lock());
}
void GameObject::UnParent() {
	SetParent(GetRoot());
}

void GameObject::SetUUID(std::string const& uuid_)
{
	instances.erase(GetUUID());
	UUIDObject::SetUUID(uuid_);
	instances[uuid_] = this;
}

void GameObject::Delete() {
	std::shared_ptr<GameObject> me;
	if (parent.expired()) return;

	auto parentLock = parent.lock();
	for (auto it = parentLock->children.begin(); it != parentLock->children.end(); it++) {
		if (it->get() == this) {
			me = *it;
			parentLock->children.erase(it);
			break;
		}
	}
	//for (size_t i = 0; i < parentLock->children.size(); i++) {
	//	if (parentLock->children[i].get() == this) {
	//		me = parentLock->children[i];
	//		parentLock->children.erase(parentLock->children.begin() + i);
	//		break;
	//	}
	//}
}

void GameObject::DeleteChildren()
{
	children.clear();
}

//void GameObject::DestroyAll()
//{
//	for (auto& u : SceneManager::GetScenes()) {
//		u->GetRoot()->Delete();
//	}
//}

void GameObject::PrintHierarchy(int depth, std::shared_ptr<GameObject> go) {
	for (int i = 0; i < depth; ++i)
		std::cout << "  ";
	std::cout << "- " << go->name << '\n';
	for (const auto& child : go->children) {
		PrintHierarchy(depth + 1, child);
	}
}

//std::shared_ptr<GameObject> GameObject::GetSharedPtr() {
//	return GetMySharedPtr<GameObject>();
//	//if (parent.expired()) return GetRoot();
//	//for (auto& u : parent.lock()->children) {
//	//	if (u.get() == this) return u;
//	//}
//	//return nullptr;
//}

std::shared_ptr<GameObject> GameObject::GetRoot() { 
	auto scene = SceneManager::GetLastScene();
	return scene ? scene->GetRoot() : nullptr;
}

std::shared_ptr<GameObject> GameObject::Copy()
{
	std::shared_ptr<GameObject> go;
	Text newName = GetValidName(name);

	if (void* transform_ptr = dynamic_cast<Transform2D*>(transform.get())) {
		go = GameObject::Create(newName);
		auto& typer = Typer::Get(typeid(Transform2D).hash_code());
		typer._from_json(dynamic_cast<Transform2D*>(go->transform.get()), typer._to_json(transform_ptr, 0), 0);
	}
	else {
		transform_ptr = dynamic_cast<Transform3D*>(transform.get());
		go = GameObject::Create3D(newName);
		auto& typer = Typer::Get(typeid(Transform3D).hash_code());
		typer._from_json(dynamic_cast<Transform3D*>(go->transform.get()), typer._to_json(transform_ptr, 0), 0);
	}


	go->SetActive(isActive);
	go->SetParent(parent);
	go->SetNewPositionInParent(GetPositionInParent() + 1);

	for (auto& pair : components) {
		auto new_comp = go->AddComponent(pair.first);

		auto sci = StaticClassInfo::GetInfo(pair.first);
		auto ptr = sci->cast_to_derived_from_component(pair.second);
		Json data = Typer::Get(pair.first)._to_json(ptr.get(), 0);

		auto new_ptr = sci->cast_to_derived_from_component(new_comp);
		Typer::Get(pair.first)._from_json(new_ptr.get(), data, 0);
	}

	for (auto& u : children) {
		u->Copy()->SetParent(go);
	}

	return go;
}

Json GameObject::SaveToJson()
{
	Json data;

	data["name"] = Type::GetTypeTemp(GetName()).ToJson();
	data["uuid"] = Type::GetTypeTemp(GetUUID()).ToJson();
	data["renderState"] = Type::GetTypeTemp((int)materialType).ToJson();
	data["isActive"] = Type::GetTypeTemp(GetActive()).ToJson();

	auto& j_transform = data["transform"];
	j_transform["uuid"] = Type::GetTypeTemp(transform->GetUUID()).ToJson();

	if (Transform2D* ptr2d = dynamic_cast<Transform2D*>(transform.get())) {
		j_transform["data"] = Typer::Get(typeid(Transform2D).hash_code())._to_json(ptr2d, 0);
		j_transform["hash"] = typeid(Transform2D).hash_code();
	}

	else if (Transform3D* ptr3d = dynamic_cast<Transform3D*>(transform.get())) {
		j_transform["data"] = Typer::Get(typeid(Transform3D).hash_code())._to_json(ptr3d, 0);
		j_transform["hash"] = typeid(Transform3D).hash_code();
	}

	for (auto& pair : components) {
		Json comp_data;
		comp_data["hash"] = Type::GetType(pair.first).ToJson();
		comp_data["uuid"] = Type::GetTypeTemp(pair.second->GetUUID()).ToJson();

		auto sci = StaticClassInfo::GetInfo(pair.first);
		auto ptr = sci->cast_to_derived_from_component(pair.second);
		comp_data["data"] = Typer::Get(pair.first)._to_json(ptr.get(), 0);

		data["components"].push_back(comp_data);
	}

	for (auto& child : children) {
		data["children"].push_back(child->SaveToJson());
	}

	return data;
}

void GameObject::LoadFromJson(Json const& data, std::shared_ptr<GameObject> parent)
{
	Text name;
	std::string uuid;
	bool isActive;
	size_t hash;
	int renderState{ 0 };

	Typer::Get<Text>()._from_json(&name, data["name"], 0);
	Typer::Get<std::string>()._from_json(&uuid, data["uuid"], 0);
	Typer::Get<int>()._from_json(&renderState, data["renderState"], 0);
	Typer::Get<bool>()._from_json(&isActive, data["isActive"], 0);

	auto& transform = data["transform"];
	std::string transform_uuid;
	size_t transform_hash;

	Typer::Get<std::string>()._from_json(&transform_uuid, transform["uuid"], 0);
	Typer::Get<size_t>()._from_json(&transform_hash, transform["hash"], 0);


	std::shared_ptr<GameObject> obj;
	void* transform_ptr{ nullptr };

	if (transform_hash == typeid(Transform2D).hash_code()) {
		obj = GameObject::CreateOnParent(name, parent);
		transform_ptr = dynamic_cast<Transform2D*>(obj->transform.get());
	}
	else {
		obj = GameObject::CreateOnParent3D(name, parent);
		transform_ptr = dynamic_cast<Transform3D*>(obj->transform.get());
	}
	obj->transform->SetUUID(transform_uuid);
	Typer::Get(transform_hash)._from_json(transform_ptr, transform["data"], 0);

	obj->SetUUID(uuid);
	obj->SetActive(isActive);
	obj->materialType = (Material::Type)renderState;

	if(data.contains("components"))
	for (auto& comp_data : data["components"]) {
		Typer::Get<std::string>()._from_json(&uuid, comp_data["uuid"], 0);
		Typer::Get<size_t>()._from_json(&hash, comp_data["hash"], 0);

		if (!StaticClassInfo::HasType(hash)) {
			Logger::LogErrLST("Not found Component with hash {} for {} GameObject", hash, name.string());
			continue;
		}

		auto sci = StaticClassInfo::GetInfo(hash);
		auto comp = obj->AddComponent(hash);

		auto ptr = sci->cast_to_derived_from_component(comp);
		Typer::Get(hash)._from_json(ptr.get(), comp_data["data"], 0);
		comp->SetUUID(uuid);
	}

	if(data.contains("children"))
	for (auto& child : data["children"]) {
		LoadFromJson(child, obj);
	}
}

void GameObject::LoadFromJson(Json const& data, std::shared_ptr<GameObject> parent, size_t pos_on_parent)
{
	Text name;
	std::string uuid;
	bool isActive;
	size_t hash;
	Typer::Get<Text>()._from_json(&name, data["name"], 0);
	Typer::Get<std::string>()._from_json(&uuid, data["uuid"], 0);
	Typer::Get<bool>()._from_json(&isActive, data["isActive"], 0);

	auto& transform = data["transform"];
	std::string transform_uuid;
	size_t transform_hash;

	Typer::Get<std::string>()._from_json(&transform_uuid, transform["uuid"], 0);
	Typer::Get<size_t>()._from_json(&transform_hash, transform["hash"], 0);


	std::shared_ptr<GameObject> obj;
	void* transform_ptr{ nullptr };

	if (transform_hash == typeid(Transform2D).hash_code()) {
		obj = GameObject::CreateOnParentWithPos(name, parent, pos_on_parent);
		transform_ptr = dynamic_cast<Transform2D*>(obj->transform.get());
	}
	else {
		obj = GameObject::CreateOnParent3DWithPos(name, parent, pos_on_parent);
		transform_ptr = dynamic_cast<Transform3D*>(obj->transform.get());
	}
	obj->transform->SetUUID(transform_uuid);
	Typer::Get(transform_hash)._from_json(transform_ptr, transform["data"], 0);

	obj->SetUUID(uuid);
	obj->SetActive(isActive);

	if (data.contains("components"))
		for (auto& comp_data : data["components"]) {
			Typer::Get<std::string>()._from_json(&uuid, comp_data["uuid"], 0);
			Typer::Get<size_t>()._from_json(&hash, comp_data["hash"], 0);

			if (!StaticClassInfo::HasType(hash)) {
				Logger::LogErrLST("Not found Component with hash {} for {} GameObject", hash, name.string());
				continue;
			}

			auto sci = StaticClassInfo::GetInfo(hash);
			auto comp = obj->AddComponent(hash);

			auto ptr = sci->cast_to_derived_from_component(comp);
			Typer::Get(hash)._from_json(ptr.get(), comp_data["data"], 0);
			comp->SetUUID(uuid);
		}

	if (data.contains("children"))
		for (auto& child : data["children"]) {
			LoadFromJson(child, obj);
		}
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

//void GameObject::Init()
//{
//	auto go = std::make_shared<GameObject>("__Root_GameObject__");
//	go->transform = go->AddComponent<Transform>();
//	_Root = go;
//}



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

void GameObject::SetName(Text const& _name)
{
	names.erase(name);

	name = GetValidName(_name);

	names.insert(name);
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


std::shared_ptr<Component> GameObject::AddComponent(size_t hash)
{
	if (components.contains(hash)) 
	{
		return components[hash];
	}

	auto sci = StaticClassInfo::GetInfo(hash);
	auto ptr = sci->make_new();
	auto comp = components[hash] = sci->try_cast_to_component(ptr);
	comp->gameObject = GetSharedPtr<GameObject>();
	comp->Awake();
	if (programStarted)
		comp->Start();

	return comp;
}
Text GameObject::GetValidName(Text preferredName)
{
	if (!names.contains(preferredName)) return preferredName;

	if (preferredName.ends_with(')')) {
		size_t pos = preferredName.rfind('(');
		if (pos != std::string::npos) {
			auto raw_ind = preferredName.substr(pos + 1);
			raw_ind.pop_back();
			size_t i = std::stoull(raw_ind); i++;
			preferredName = preferredName.substr(0, pos);

			for(;;i++) {
				Text newName = preferredName + '(' + std::to_string(i) + ')';
				if (!names.contains(newName)) return newName;
			}
		}
	}

	size_t i = 1;
	for (;; i++) {
		Text newName = preferredName + '(' + std::to_string(i) + ')';
		if (!names.contains(newName)) return newName;
	}
}
//void GameObject::RecursiveUpdateCounters(std::shared_ptr<GameObject> start, size_t shift)
//{
//	if (!start) return;
//	start->childrenCount += shift;
//	RecursiveUpdateCounters(start->parent.lock(), shift);
//}
std::shared_ptr<Component> GameObject::AddComponent(std::shared_ptr<Component> comp, size_t hash)
{
	if (components.contains(hash))
	{
		return components[hash];
	}

	components[hash] = comp;
	comp->gameObject = GetSharedPtr<GameObject>();
	comp->Awake();
	if (programStarted)
		comp->Start();

	return components[hash];
}


bool GameObject::HasComponent(size_t hash)
{
	return components.contains(hash);
}


std::shared_ptr<Component> GameObject::GetComponent(size_t hash)
{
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

std::multiset<ComponentWithPriorityID> GameObject::GetComponentsSorted()
{
	std::multiset<ComponentWithPriorityID> comp;
	for (auto i : components) {
		comp.emplace(i.second, i.first);
	}
	return comp;
}

const std::map<size_t, std::shared_ptr<Component>>& GameObject::GetComponentsRef()
{
	return components;
}


//void GameObject::DeleteComponent(std::shared_ptr<Component> comp) // не логичная функция
//{
//	components.erase(std::dynamic_pointer_cast<Object>(comp)->GetHashCode());
//	comp->OnDestroy();
//}


void GameObject::DeleteComponent(size_t hash) // логичная функция
{
	if (!components.contains(hash)) return;
	components[hash]->OnDestroy();
	components.erase(hash);
}

// не требуются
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


std::shared_ptr<GameObject> GameObject::FindByName(Text const& name)
{
	std::shared_ptr<GameObject> find;
	for (auto& u : SceneManager::GetScenes()) {
		if (RecursiveFind(find, u->GetRoot(), name))
			return find;
	}
	return nullptr;
}

bool GameObject::RecursiveFind(std::shared_ptr<GameObject>& _find, std::shared_ptr<GameObject> _now, Text const& _name)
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

ComponentWithPriorityID::ComponentWithPriorityID(std::shared_ptr<Component> component, size_t hash) 
	: component(component), hash(hash)
{
	priority = StaticClassInfo::GetInfo(hash)->priority;
}

bool ComponentWithPriorityID::operator<(const ComponentWithPriorityID& other) const
{
	if (priority != other.priority) {
		return priority > other.priority; // Сначала сравниваем по priority
	}
	return hash < other.hash; // Если priority одинаковый, сравниваем по hash
}

//bool ComponentWithPriorityID::operator==(const ComponentWithPriorityID& other) const
//{
//	return priority == other.priority;
//}
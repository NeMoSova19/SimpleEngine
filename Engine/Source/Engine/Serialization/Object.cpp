#include <Engine/Serialization/Object.hpp>
#include <Engine/Serialization/Type.hpp>
#include <Engine/Serialization/StaticClassInfo.hpp>


Object::Object()
{
    //uuid = UID::Generate();
    //objects[uuid] = this;
}

Object::Object(Object const& other)
{
    //uuid = UID::Generate();
    //objects[uuid] = this;
}

Object::Object(Object&& other) noexcept
{
    //uuid = other.uuid;
    //objects[uuid] = this;
}

Object::~Object() {
    //objects.erase(uuid);
}

Object& Object::operator=(Object const& other)
{
    //uuid = UID::Generate();
    //objects[uuid] = this;
    return *this;
}

Object& Object::operator=(Object&& other) noexcept
{
    //uuid = other.uuid;
    //objects[uuid] = this;
    return *this;
}

std::shared_ptr<Object> Object::GetSharedPtr() {
    try {
        return shared_from_this();
    }
    catch (...) {
        return std::shared_ptr<Object>(this, [](Object*) {});
    }
}

std::shared_ptr<Object> Object::GetObjectByUUID(std::string uuid)
{
    //if (objects.contains(uuid))
    //{
    //    return objects[uuid]->GetSharedPtr();
    //}
    return nullptr;
}

void Object::SetUUID(std::string const& uuid)
{
    //objects.erase(uuid);
    this->uuid = uuid;
    //objects[uuid] = this;
}

std::string Object::GetUUID()
{
    return uuid;
}


const size_t Object::GetHashCode() const {
    return GetHashCode_();
}
const std::string Object::GetTypeName() const {
    return GetTypeName_();
}
std::shared_ptr<StaticClassInfo> Object::GetStaticClassInfo() const {
    return StaticClassInfo::GetInfo(GetHashCode_());
}
std::shared_ptr<Object> Object::New() const {
    return New_();
}
std::shared_ptr<Object> Object::Copy() const {
    if constexpr (std::is_copy_constructible_v<Object>) {
        return std::make_shared<Object>(*dynamic_cast<const Object*>(this));
    } return nullptr;
}
const size_t Object::GetHashCode_() {
    const static size_t __hash__code__ = typeid(Object).hash_code(); return __hash__code__;
}
const std::string Object::GetTypeName_() {
    const static std::string __class__name__ = []() { std::string rawType = typeid(Object).name(); std::stringstream ss(rawType); std::string lastWord = "", word; while (ss >> word) {
        lastWord = word;
    } return lastWord; }(); return __class__name__;
}
std::shared_ptr<Object> Object::New_() {
    if constexpr (std::is_constructible_v<Object>) {
        return std::make_shared<Object>();
    } return nullptr;
}

Object::_::_() {
    std::shared_ptr<StaticClassInfo> type = StaticClassInfo::RegisterType(GetHashCode_()); type->name = GetTypeName_(); type->Make = []() {return New_(); }; type->file = "Engine\\Includes\\Engine\\Serialization\\Object.hpp"; type->isComponent = std::is_base_of_v<Component, Object> & !std::is_same_v<Component, Object>;
    //type->methods.emplace_back("uuid", [](Object* ptr) {return ::Type::GetType(dynamic_cast<Object*>(ptr)->uuid); });
}
Object::_::~_() {
    StaticClassInfo::UnregisterType(GetHashCode_());
}
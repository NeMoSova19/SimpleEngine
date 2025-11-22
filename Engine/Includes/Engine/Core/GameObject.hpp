#pragma once

#include <map>
#include <vector>
#include <list>
#include <string>
#include <memory>
#include <Engine/Settings.hpp>
#include <Engine/Localization/Text.hpp>
#include <set>
#include <unordered_set>
#include <Engine/Serialization/Serialization.hpp>
#include <ImGUI/imgui.h>
#include <Engine/Graphics/Material.hpp>

struct ITransform;
struct Component;


struct ENGINE_API ComponentWithPriorityID {
    ComponentWithPriorityID(std::shared_ptr<Component> component, size_t hash);

    // Оператор сравнения для multiset
    bool operator<(const ComponentWithPriorityID& other) const;

    size_t                     hash;
    std::shared_ptr<Component> component;
    size_t                     priority{ 0 };
};

// Специализация std::hash для ComponentWithPriorityID
namespace std {
    template <>
    struct hash<ComponentWithPriorityID> {
        size_t operator()(const ComponentWithPriorityID& obj) const {
            return obj.priority;
        }
    };
}

class Scene;

struct ENGINE_API GameObject : public UUIDObject
{
    friend Scene;

    // Публичные поля
    std::unique_ptr<ITransform>     transform;
    std::weak_ptr<GameObject>       parent;
    Material::Type materialType{ Material::Type::Opaque }; // пока думаю куда кинуть
    float distanceToCamera{ std::numeric_limits<float>::max() }; // временное решение (расстояние до камеры в квадрате)
    
    // Статические поля
    static inline bool programStarted{ false };

    // Конструкторы и деструктор
    GameObject(const GameObject&) = delete;
    GameObject& operator=(const GameObject&) = delete;
    GameObject(Text name = "GameObject");
    virtual ~GameObject();

    // Статические методы создания объектов
    static std::shared_ptr<GameObject> Create(Text const& name = "GameObject");
    static std::shared_ptr<GameObject> Create3D(Text const& name = "GameObject");
    static std::shared_ptr<GameObject> CreateRoot(Text const& name);
    static std::shared_ptr<GameObject> CreateOnParent(Text const& name, std::shared_ptr<GameObject> parent);
    static std::shared_ptr<GameObject> CreateOnParent3D(Text const& name, std::shared_ptr<GameObject> parent);
    static std::shared_ptr<GameObject> CreateOnParentWithPos(Text const& name, std::shared_ptr<GameObject> parent, size_t pos);
    static std::shared_ptr<GameObject> CreateOnParent3DWithPos(Text const& name, std::shared_ptr<GameObject> parent, size_t pos);

    // Методы управления иерархией
    void UnParent();
    void SetParent(std::shared_ptr<GameObject> newParentLock);
    void SetNewPositionInParent(size_t pos);
    size_t GetPositionInParent() const;
    void SetParent(std::weak_ptr<GameObject> newParentWeak);
    std::weak_ptr<GameObject> GetParent() const { return parent; }
    std::shared_ptr<GameObject> GetParentLock() const { return parent.lock(); }
    bool HasParent() const { return !parent.expired(); }

    //std::shared_ptr<GameObject> GetSharedPtr();

    // Методы удаления объектов
    void SetUUID(std::string const& uuid) override;
    void Delete();
    void DeleteChildren();
    //static void DestroyAll();

    // Методы работы с компонентами
    std::shared_ptr<Component> AddComponent(size_t hash);
    template<class T>
    std::shared_ptr<T> AddComponent() {
        return std::dynamic_pointer_cast<T>(AddComponent(std::make_shared<T>(), typeid(T).hash_code()));
    }

    bool HasComponent(size_t hash);
    template<class T>
    bool HasComponent() {
        size_t hash = typeid(T).hash_code();
        return components.contains(hash);
    }

    std::shared_ptr<Component> GetComponent(size_t hash);
    template<class T>
    std::shared_ptr<T> GetComponent() {
        size_t hash = typeid(T).hash_code();
        if (!components.contains(hash)) {
            throw std::exception("GetComponent<T>: component not found");
            return nullptr;
        }
        return std::dynamic_pointer_cast<T>(components[hash]);
    }

    std::vector<std::shared_ptr<Component>> GetComponents();
    std::multiset<ComponentWithPriorityID> GetComponentsSorted();
    const std::map<size_t, std::shared_ptr<Component>>& GetComponentsRef();

    //void DeleteComponent(std::shared_ptr<Component> comp);
    void DeleteComponent(size_t hash);

    // Методы поиска объектов
    static std::shared_ptr<GameObject> FindByName(Text const& name);
    static void PrintHierarchy(int depth = 0, std::shared_ptr<GameObject> go = GetRoot());

    // Методы управления состоянием
    void SetActive(bool _b);
    bool GetActive();

    // Методы работы с именем
    Text GetName() { return this->name; }
    void SetName(Text const& name);

    // Методы доступа к детям
    std::list<std::shared_ptr<GameObject>>& GetChildren() { return children; }
    static std::shared_ptr<GameObject> GetRoot(); // private

    static std::unordered_map<std::string, GameObject*>& GetAllInstances() { return instances; }

    std::shared_ptr<GameObject> Copy();

    Json SaveToJson();

    static void LoadFromJson(Json const& data, std::shared_ptr<GameObject> parent);
    
    static void LoadFromJson(Json const& data, std::shared_ptr<GameObject> parent, size_t pos_on_parent);
    
private:

    // Приватные поля
    std::list<std::shared_ptr<GameObject>>          children;
    std::map<size_t, std::shared_ptr<Component>>    components;
    bool                                            isActive{ true };
    Text                                            name{ "GameObject" };

    static inline std::unordered_map<std::string, GameObject*> instances{};
    static inline std::unordered_set<Text> names;

    // Приватные методы
    static Text GetValidName(Text prefferedName);
    std::shared_ptr<Component> AddComponent(std::shared_ptr<Component> comp, size_t hash);
    static bool RecursiveFind(std::shared_ptr<GameObject>&, std::shared_ptr<GameObject>, Text const&);
    bool RecursiveFind(std::shared_ptr<GameObject>& find, std::shared_ptr<GameObject> from = std::shared_ptr<GameObject>());

    CLASSREGISTER1(GameObject)
        type->inspectorViewPtr = [](Type& var, std::string name, size_t id)
        {
            std::shared_ptr<SharedObject_> obj = var.CastToSharedObject();
            std::shared_ptr<GameObject> gameObj = std::dynamic_pointer_cast<GameObject>(obj);
            size_t ptr_id = var.GetAddress();

            if (gameObj)
            {

                if (ImGui::Button(std::format("{}##{}", gameObj->GetName().string(), ptr_id).c_str())) {
                    ImGui::OpenPopup(std::format("Select object [{}]##{}", var.type->pointer_type_name, ptr_id).c_str());
                }
            }
            else
            {
                if (ImGui::Button(std::format("None [{}]##{}", var.type->pointer_type_name, ptr_id).c_str())) {
                    ImGui::OpenPopup(std::format("Select object [{}]##{}", var.type->pointer_type_name, ptr_id).c_str());
                }
            }

            if (ImGui::BeginPopupModal(std::format("Select object [{}]##{}", var.type->pointer_type_name, ptr_id).c_str(), NULL, ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoSavedSettings)) {

                ImGui::BeginChild(std::format("ObjectList", ptr_id).c_str(), ImVec2(400, 300), true);
                if (ImGui::Button(std::format("None", ptr_id).c_str())) {
                    var.ResetShared();
                    ImGui::EndChild();
                    ImGui::CloseCurrentPopup();
                    ImGui::EndPopup();
                    return;
                }

                for (auto& [_, inst] : instances) {
                    if (ImGui::Button(std::format("{}##{}", inst->GetName().string(), ptr_id).c_str())) {
                        var.ResetShared(inst->GetSharedPtr());
                        ImGui::CloseCurrentPopup();
                    }

                }

                ImGui::EndChild();

                if (ImGui::Button("Close")) {
                    ImGui::CloseCurrentPopup();
                }

                ImGui::EndPopup();
            }
        };
    CLASSREGISTER2
};
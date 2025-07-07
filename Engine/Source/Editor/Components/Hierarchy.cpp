#include <Editor/Components/Hierarchy.hpp>
#include <Engine/Core/UniqueID.hpp>
#include <Engine/Components/UI/Button.hpp>
#include <Engine/Components/Controller/Controller.hpp>
#include <Engine/Components/Camera/Camera.hpp>
#include <Engine/Components/2D/Image.hpp>
#include <Engine/Scene/SceneManager.hpp>
#include <ImGUI/ImGUI.hpp>
#include <Editor/Components/CommandHistory.hpp>
#include <Editor/Components/EditorCamera.hpp>
#include <Engine/Localization/Text.hpp>

class HierarchyDeleteObjectCommand : public ICommand {
public:
    HierarchyDeleteObjectCommand(std::shared_ptr<GameObject> obj)
    {
        selfUUID = obj->GetUUID();
        parentUUID = obj->HasParent() ? obj->GetParentLock()->GetUUID() : "";
        posOnParent = obj->GetPositionInParent();
        data = SaveGameObject(obj);
    }

    static Json SaveGameObject(std::shared_ptr<GameObject> go) {
        Json obj_data;
        obj_data["name"] = Type::GetTypeTemp(go->GetName()).ToJson();
        obj_data["uuid"] = Type::GetTypeTemp(go->GetUUID()).ToJson();
        obj_data["isActive"] = Type::GetTypeTemp(go->GetActive()).ToJson();
        
        for (auto& pair : go->GetComponentsRef()) {
            Json comp_data;
            comp_data["hash"] = Type::GetType(pair.first).ToJson();
            comp_data["uuid"] = Type::GetTypeTemp(pair.second->GetUUID()).ToJson();

            auto sci = StaticClassInfo::GetInfo(pair.first);
            auto ptr = sci->cast_to_derived_from_component(pair.second);
            comp_data["data"] = Typer::Get(pair.first)._to_json(ptr.get(), 0);

            obj_data["components"].push_back(comp_data);
        }
        RecursiveSaveGO(obj_data["children"], go);
        return obj_data;
    }

    static void RecursiveSaveGO(Json& data, std::shared_ptr<GameObject> go) {
        for (auto& u : go->GetChildren()) {
            Json obj_data;
            obj_data["name"] = Type::GetTypeTemp(u->GetName()).ToJson();
            obj_data["uuid"] = Type::GetTypeTemp(u->GetUUID()).ToJson();
            obj_data["isActive"] = Type::GetTypeTemp(u->GetActive()).ToJson();
            
            for (auto& pair : u->GetComponentsRef()) {
                Json comp_data;
                comp_data["hash"] = Type::GetType(pair.first).ToJson();
                comp_data["uuid"] = Type::GetTypeTemp(pair.second->GetUUID()).ToJson();

                auto sci = StaticClassInfo::GetInfo(pair.first);
                auto ptr = sci->cast_to_derived_from_component(pair.second);
                comp_data["data"] = Typer::Get(pair.first)._to_json(ptr.get(), 0);

                obj_data["components"].push_back(comp_data);
            }
            RecursiveSaveGO(obj_data["children"], u);
            data.push_back(obj_data);
        }
    }

    void LoadGameObject() {
        Text name;
        std::string uuid;
        bool isActive;
        size_t hash;
        Typer::Get<Text>()._from_json(&name, data["name"], 0);
        Typer::Get<std::string>()._from_json(&uuid, data["uuid"], 0);
        Typer::Get<bool>()._from_json(&isActive, data["isActive"], 0);

        auto obj = GameObject::CreateOnParentWithPos(name, UUIDObject::GetObjectByUUID<GameObject>(parentUUID), posOnParent);
        obj->SetUUID(uuid);
        obj->SetActive(isActive);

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
        RecursiveLoadGO(data["children"], obj);
    }

    static void RecursiveLoadGO(Json& data, std::shared_ptr<GameObject> root) {
        for (auto& obj_data : data) {
            Text name;
            std::string uuid;
            bool isActive;
            size_t hash;
            Typer::Get<Text>()._from_json(&name, obj_data["name"], 0);
            Typer::Get<std::string>()._from_json(&uuid, obj_data["uuid"], 0);
            Typer::Get<bool>()._from_json(&isActive, obj_data["isActive"], 0);

            auto obj = GameObject::CreateOnParent(name, root);
            obj->SetUUID(uuid);
            obj->SetActive(isActive);

            for (auto& comp_data : obj_data["components"]) {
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
            RecursiveLoadGO(obj_data["children"], obj);

        }
    }

    void Execute() override {
        UUIDObject::GetObjectByUUID<GameObject>(selfUUID)->Delete();
    }

    void Unexecute() override {
        LoadGameObject();
    }

private:
    std::string selfUUID;
    std::string parentUUID;
    size_t posOnParent;
    Json data;
};

class HierarchyCopyObjectCommand : public ICommand {
public:
    HierarchyCopyObjectCommand(std::shared_ptr<GameObject> copy)
    {
        copyUUID = copy->GetUUID();
        parentUUID = copy->HasParent() ? copy->GetParentLock()->GetUUID() : "";
        posOnParent = copy->GetPositionInParent();
        data = SaveGameObject(copy);
    }

    static Json SaveGameObject(std::shared_ptr<GameObject> go) {
        Json obj_data;
        obj_data["name"] = Type::GetTypeTemp(go->GetName()).ToJson();
        obj_data["uuid"] = Type::GetTypeTemp(go->GetUUID()).ToJson();
        obj_data["isActive"] = Type::GetTypeTemp(go->GetActive()).ToJson();

        for (auto& pair : go->GetComponentsRef()) {
            Json comp_data;
            comp_data["hash"] = Type::GetType(pair.first).ToJson();
            comp_data["uuid"] = Type::GetTypeTemp(pair.second->GetUUID()).ToJson();

            auto sci = StaticClassInfo::GetInfo(pair.first);
            auto ptr = sci->cast_to_derived_from_component(pair.second);
            comp_data["data"] = Typer::Get(pair.first)._to_json(ptr.get(), 0);

            obj_data["components"].push_back(comp_data);
        }
        RecursiveSaveGO(obj_data["children"], go);
        return obj_data;
    }

    static void RecursiveSaveGO(Json& data, std::shared_ptr<GameObject> go) {
        for (auto& u : go->GetChildren()) {
            Json obj_data;
            obj_data["name"] = Type::GetTypeTemp(u->GetName()).ToJson();
            obj_data["uuid"] = Type::GetTypeTemp(u->GetUUID()).ToJson();
            obj_data["isActive"] = Type::GetTypeTemp(u->GetActive()).ToJson();

            for (auto& pair : u->GetComponentsRef()) {
                Json comp_data;
                comp_data["hash"] = Type::GetType(pair.first).ToJson();
                comp_data["uuid"] = Type::GetTypeTemp(pair.second->GetUUID()).ToJson();

                auto sci = StaticClassInfo::GetInfo(pair.first);
                auto ptr = sci->cast_to_derived_from_component(pair.second);
                comp_data["data"] = Typer::Get(pair.first)._to_json(ptr.get(), 0);

                obj_data["components"].push_back(comp_data);
            }
            RecursiveSaveGO(obj_data["children"], u);
            data.push_back(obj_data);
        }
    }

    void LoadGameObject() {
        Text name;
        std::string uuid;
        bool isActive;
        size_t hash;
        Typer::Get<Text>()._from_json(&name, data["name"], 0);
        Typer::Get<std::string>()._from_json(&uuid, data["uuid"], 0);
        Typer::Get<bool>()._from_json(&isActive, data["isActive"], 0);

        auto obj = GameObject::CreateOnParentWithPos(name, UUIDObject::GetObjectByUUID<GameObject>(parentUUID), posOnParent);
        obj->SetUUID(uuid);
        obj->SetActive(isActive);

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
        RecursiveLoadGO(data["children"], obj);
    }

    static void RecursiveLoadGO(Json& data, std::shared_ptr<GameObject> root) {
        for (auto& obj_data : data) {
            Text name;
            std::string uuid;
            bool isActive;
            size_t hash;
            Typer::Get<Text>()._from_json(&name, obj_data["name"], 0);
            Typer::Get<std::string>()._from_json(&uuid, obj_data["uuid"], 0);
            Typer::Get<bool>()._from_json(&isActive, obj_data["isActive"], 0);

            auto obj = GameObject::CreateOnParent(name, root);
            obj->SetUUID(uuid);
            obj->SetActive(isActive);

            for (auto& comp_data : obj_data["components"]) {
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
            RecursiveLoadGO(obj_data["children"], obj);

        }
    }

    void Execute() override {
        LoadGameObject();
    }

    void Unexecute() override {
        UUIDObject::GetObjectByUUID<GameObject>(copyUUID)->Delete();
    }

private:
    std::string copyUUID;
    std::string parentUUID;
    size_t posOnParent;
    Json data;
};

class HierarchyNewPositionCommand : public ICommand {
public:
    HierarchyNewPositionCommand(std::shared_ptr<GameObject> obj, size_t oldPos, size_t newPos)
        : oldPos(oldPos), newPos(newPos)
    {
        selfUUID = obj->GetUUID();
    }

    void Execute() override {
        UUIDObject::GetObjectByUUID<GameObject>(selfUUID)->SetNewPositionInParent(newPos);
    }

    void Unexecute() override {
        UUIDObject::GetObjectByUUID<GameObject>(selfUUID)->SetNewPositionInParent(oldPos);
    }

private:
    std::string selfUUID;
    size_t oldPos;
    size_t newPos;
};

class HierarchyNewPositionNewParentCommand : public ICommand {
public:
    HierarchyNewPositionNewParentCommand(std::shared_ptr<GameObject> obj, std::shared_ptr<GameObject> newParent, size_t oldPos, size_t newPos)
        : oldPos(oldPos), newPos(newPos)
    {
        oldParentUUID = obj->GetParentLock()->GetUUID();
        newParentUUID = newParent->GetUUID();
        selfUUID = obj->GetUUID();
    }

    void Execute() override {
        UUIDObject::GetObjectByUUID<GameObject>(selfUUID)->SetParent(UUIDObject::GetObjectByUUID<GameObject>(newParentUUID));
        UUIDObject::GetObjectByUUID<GameObject>(selfUUID)->SetNewPositionInParent(newPos);
    }

    void Unexecute() override {
        UUIDObject::GetObjectByUUID<GameObject>(selfUUID)->SetParent(UUIDObject::GetObjectByUUID<GameObject>(oldParentUUID));
        UUIDObject::GetObjectByUUID<GameObject>(selfUUID)->SetNewPositionInParent(oldPos);
    }

private:
    std::string selfUUID;
    std::string oldParentUUID;
    std::string newParentUUID;
    size_t oldPos;
    size_t newPos;
};

class HierarchyNewParentCommand : public ICommand {
public:
    HierarchyNewParentCommand(std::shared_ptr<GameObject> obj, std::shared_ptr<GameObject> newParent, size_t oldPos)
        : oldPos(oldPos)
    {
        oldParentUUID = obj->GetParentLock()->GetUUID();
        newParentUUID = newParent->GetUUID();
        selfUUID = obj->GetUUID();
    }

    void Execute() override {
        UUIDObject::GetObjectByUUID<GameObject>(selfUUID)->SetParent(UUIDObject::GetObjectByUUID<GameObject>(newParentUUID));
    }

    void Unexecute() override {
        UUIDObject::GetObjectByUUID<GameObject>(selfUUID)->SetParent(UUIDObject::GetObjectByUUID<GameObject>(oldParentUUID));
        UUIDObject::GetObjectByUUID<GameObject>(selfUUID)->SetNewPositionInParent(oldPos);
    }

private:
    std::string selfUUID;
    std::string oldParentUUID;
    std::string newParentUUID;
    size_t oldPos;
};

void Hierarchy::Awake() {
	//IsActive = false;
}

void InvisibleWideSeparator(float height = 1.0f, float width = -1.0f) {
    if (width < 0.0f) {
        width = ImGui::GetContentRegionAvail().x; // Автоматически занимает всю доступную ширину
    }
    ImGui::Dummy(ImVec2(width, height)); // Создаем невидимый сепаратор
}

size_t grabIndex{ 0 };

bool Hierarchy::RecursiveVisit(std::shared_ptr<GameObject> go, float parentIndent) {
    //ImGui::Indent(2);
    size_t ind{ 1 };
    for (const auto& u : go->GetChildren()) {
        if (!u) continue;

        // Проверяем, есть ли у объекта дети
        bool hasChildren = !u->GetChildren().empty();
        float offset = (hasChildren ? 0 : ImGui::GetTreeNodeToLabelSpacing()) + ImGui::GetTreeNodeToLabelSpacing();
        ImGui::SetCursorPosX(parentIndent + offset);

        struct TreePopGuard {
            bool isNode{ false };
            ~TreePopGuard() { if(isNode) ImGui::TreePop(); }
        } guard;

        // Создаем TreeNode для каждого объекта с учетом наличия детей
        if(!u->GetActive()) ImGui::PushStyleColor(ImGuiCol_Text, { 1.f,1.f,1.f,0.7f });
        bool node_open;
        if (hasChildren) {
            node_open = ImGui::TreeNodeEx(
                std::format("{}##{}", u->GetName().string(), u->GetUUID()).c_str(),
                ImGuiTreeNodeFlags_OpenOnArrow | ImGuiTreeNodeFlags_SpanAvailWidth | ImGuiTreeNodeFlags_DefaultOpen,
                "%s", u->GetName().string().c_str()
            );
            guard.isNode = node_open;
        }
        else
        {
            node_open = ImGui::Selectable(
                std::format("{}##{}", u->GetName().string(), u->GetUUID()).c_str(),
                !selectedObject.expired() && selectedObject.lock() == u
            );
        }
        if (!u->GetActive()) ImGui::PopStyleColor();

        if (ImGui::IsItemClicked()) {
            selectedObject = u;  // Запоминаем выбранный объект
        }

        // Проверяем, была ли нажата левая кнопка мыши на этой кнопке
        if (ImGui::IsItemHovered() && ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left)) {
            EditorCamera::GoToObject(u);
        }

        // Проверяем, была ли нажата правая кнопка мыши на этой кнопке
        if (ImGui::IsItemClicked(ImGuiMouseButton_Right)) {
            ImGui::OpenPopup(std::format("{}##{}", "game_object_options", u->GetUUID()).c_str());
        }

        // Отображаем контекстное меню
        if (ImGui::BeginPopup(std::format("{}##{}", "game_object_options", u->GetUUID()).c_str())) {
            if (ImGui::MenuItem("Copy")) {
                auto copy = u->Copy();
                
                CommandHistory::ExecuteCommand(std::make_unique<HierarchyCopyObjectCommand>(copy));

                ImGui::EndPopup();

                break;
            }
            if (ImGui::MenuItem("Create empty")) {
                auto go = GameObject::CreateOnParent("Empty", u);
            }
            if (ImGui::MenuItem("Create button")) {
                auto go = GameObject::CreateOnParent("Button", u);
                go->transform->SetSize({ 100, 100 });
                go->AddComponent<Button>();
                go->AddComponent<Image>()->SetColor(RGBA::Random());
            }
            if (ImGui::MenuItem("Create image")) {
                auto go = GameObject::CreateOnParent("Image", u);
                go->transform->SetSize({ 100, 100 });
                go->AddComponent<Image>()->SetColor(RGBA::Random());
            }
            if (ImGui::MenuItem("Create camera")) {
                auto go = GameObject::CreateOnParent("Camera", u);
                go->AddComponent<Camera>();
                go->AddComponent<ControllerWASD>();
            }
            ImGui::EndPopup();
        }

        if (ImGui::BeginDragDropSource()) {
            ImGui::SetDragDropPayload("DND_GAMEOBJECT", &u, sizeof(std::shared_ptr<GameObject>));
            grabIndex = ind;
            ImGui::Text(u->GetName().string().c_str());
            ImGui::EndDragDropSource();
        }

        if (ImGui::BeginDragDropTarget()) {
            if (const ImGuiPayload* payload = ImGui::AcceptDragDropPayload("DND_GAMEOBJECT")) {
                auto payloadObject = *static_cast<std::shared_ptr<GameObject>*>(payload->Data);
                if (payloadObject->parent.lock() != u)
                {
                    CommandHistory::ExecuteCommand(std::make_unique<HierarchyNewParentCommand>(payloadObject, u, grabIndex - 1));
                    payloadObject->SetParent(u);
                    ImGui::EndDragDropTarget();
                    return true;
                }
            }
            ImGui::EndDragDropTarget();
        }

        InvisibleWideSeparator(3);

        if (ImGui::BeginDragDropTarget()) {
            if (const ImGuiPayload* payload = ImGui::AcceptDragDropPayload("DND_GAMEOBJECT")) {
                auto payloadObject = *static_cast<std::shared_ptr<GameObject>*>(payload->Data);
                if (payloadObject->parent.lock() == go)
                {
                    if (ind >= grabIndex)
                    {
                        CommandHistory::ExecuteCommand(std::make_unique<HierarchyNewPositionCommand>(payloadObject, grabIndex - 1, ind - 1));
                        payloadObject->SetNewPositionInParent(ind - 1);
                    }
                    else
                    {
                        CommandHistory::ExecuteCommand(std::make_unique<HierarchyNewPositionCommand>(payloadObject, grabIndex, ind));
                        payloadObject->SetNewPositionInParent(ind);
                    }
                }
                else
                {
                    CommandHistory::ExecuteCommand(std::make_unique<HierarchyNewPositionNewParentCommand>(payloadObject, go, grabIndex - 1, ind));
                    payloadObject->SetParent(go);
                    payloadObject->SetNewPositionInParent(ind);
                }
                ImGui::EndDragDropTarget();
                return true;
            }
            ImGui::EndDragDropTarget();
        }

        ind++;

        // Если узел открыт и у него есть дети, рекурсивно обрабатываем дочерние элементы
        if (node_open && hasChildren) {
            
            if (!u->GetActive()) ImGui::PushStyleColor(ImGuiCol_Text, { 1.f,1.f,1.f,0.7f });
            if (RecursiveVisit(u, parentIndent + offset)) {
                return true;
            }
            if (!u->GetActive()) ImGui::PopStyleColor();
        }
    }
    return false;
    //ImGui::Unindent(2);
}

void Hierarchy::VisitScenes()
{
    size_t i{ 0 };
    for (auto& scene : SceneManager::GetScenes()) {
        
        if (scene->IsSecure()) continue;

        ImGui::SetCursorPosX(5);

        bool root_open = ImGui::TreeNodeEx(
            std::to_string(i++).c_str(),
            ImGuiTreeNodeFlags_DefaultOpen | ImGuiTreeNodeFlags_OpenOnArrow | ImGuiTreeNodeFlags_SpanAvailWidth,
            scene->GetName().c_str()
        );

        // Проверяем, была ли нажата правая кнопка мыши на этой кнопке
        if (ImGui::IsItemClicked(ImGuiMouseButton_Right)) {
            ImGui::OpenPopup(std::format("{}##{}", "scene_options", i).c_str());
        }

        // Отображаем контекстное меню
        if (ImGui::BeginPopup(std::format("{}##{}", "scene_options", i).c_str())) {
            if (ImGui::MenuItem("Delete")) {
                scene->Delete();
                ImGui::EndPopup();
                if (root_open) {
                    ImGui::TreePop();
                }
                break;
            }
            if (ImGui::MenuItem("Create empty")) {
                auto go = GameObject::CreateOnParent("Empty", scene->GetRoot());
            }
            if (ImGui::MenuItem("Create button")) {
                auto go = GameObject::CreateOnParent("Button", scene->GetRoot());
                go->transform->SetSize({ 100, 100 });
                go->AddComponent<Button>();
                go->AddComponent<Image>()->SetColor(RGBA::Random());
            }
            if (ImGui::MenuItem("Create image")) {
                auto go = GameObject::CreateOnParent("Image", scene->GetRoot());
                go->transform->SetSize({ 100, 100 });
                go->AddComponent<Image>()->SetColor(RGBA::Random());
            }
            if (ImGui::MenuItem("Create camera")) {
                auto go = GameObject::CreateOnParent("Camera", scene->GetRoot());
                go->AddComponent<Camera>();
                go->AddComponent<ControllerWASD>();
            }
            ImGui::EndPopup();
        }

        //if (ImGui::IsItemClicked()) {
        //    selectedObject = scene->GetRoot();  // Запоминаем выбранный объект
        //}

        if (ImGui::BeginDragDropTarget()) {
            if (const ImGuiPayload* payload = ImGui::AcceptDragDropPayload("DND_GAMEOBJECT")) {
                auto payloadObject = *static_cast<std::shared_ptr<GameObject>*>(payload->Data);
                CommandHistory::ExecuteCommand(std::make_unique<HierarchyNewParentCommand>(payloadObject, scene->GetRoot(), grabIndex));
                payloadObject->SetParent(scene->GetRoot());
            }
            ImGui::EndDragDropTarget();
        }

        InvisibleWideSeparator(3);

        if (ImGui::BeginDragDropTarget()) {
            if (const ImGuiPayload* payload = ImGui::AcceptDragDropPayload("DND_GAMEOBJECT")) {
                auto payloadObject = *static_cast<std::shared_ptr<GameObject>*>(payload->Data);
                if (payloadObject->parent.lock() == scene->GetRoot())
                {
                    CommandHistory::ExecuteCommand(std::make_unique<HierarchyNewPositionCommand>(payloadObject, grabIndex - 1, 0));
                    payloadObject->SetNewPositionInParent(0);
                }
                else
                {
                    CommandHistory::ExecuteCommand(std::make_unique<HierarchyNewPositionNewParentCommand>(payloadObject, scene->GetRoot(), grabIndex - 1, 0));
                    payloadObject->SetParent(scene->GetRoot());
                    payloadObject->SetNewPositionInParent(0);
                }
            }
            ImGui::EndDragDropTarget();
        }

        // Если корневой узел открыт, рекурсивно обрабатываем его дочерние элементы
        if (root_open) {
            RecursiveVisit(scene->GetRoot(), 5);
            ImGui::TreePop();
        }
    }

}



void Hierarchy::OnGUI() {
    if (ImGui::Begin("Hierarchy")) {

        VisitScenes();

        // Добавляем невидимый элемент для захвата Drag and Drop в пустом пространстве
        ImVec2 contentRegion = ImGui::GetContentRegionAvail(); // Получаем доступное пространство
        ImGui::Dummy(ImVec2(contentRegion.x, contentRegion.y)); // Заполняем оставшееся пространство
        
        // Проверяем, была ли нажата правая кнопка мыши на этой кнопке
        if (ImGui::IsItemClicked(ImGuiMouseButton_Right)) {
            ImGui::OpenPopup(std::format("{}##", "hierarchy_options").c_str());
        }

        // Отображаем контекстное меню
        if (ImGui::BeginPopup(std::format("{}##", "hierarchy_options").c_str())) {
            if (ImGui::MenuItem("Create scene")) {
                SceneManager::CreateNewScene();
            }
            if (ImGui::MenuItem("Create empty")) {
                auto go = GameObject::Create("Empty");
            }
            if (ImGui::MenuItem("Create button")) {
                auto go = GameObject::Create("Button");
                go->transform->SetSize({ 100, 100 });
                go->AddComponent<Button>();
                go->AddComponent<Image>()->SetColor(RGBA::Random());
            }
            if (ImGui::MenuItem("Create image")) {
                auto go = GameObject::Create("Image");
                go->transform->SetSize({ 100, 100 });
                go->AddComponent<Image>()->SetColor(RGBA::Random());
            }
            if (ImGui::MenuItem("Create camera")) {
                auto go = GameObject::Create("Camera");
                go->AddComponent<Camera>();
                go->AddComponent<ControllerWASD>();
            }
            ImGui::EndPopup();
        }

        //if (ImGui::BeginDragDropTarget()) {
        //    if (const ImGuiPayload* payload = ImGui::AcceptDragDropPayload("DND_GAMEOBJECT")) {
        //        auto payloadObject = *static_cast<std::shared_ptr<GameObject>*>(payload->Data);
        //        payloadObject->SetParent(GameObject::GetRoot());
        //    }
        //    ImGui::EndDragDropTarget();
        //
        //}

        // Проверка нажатия клавиши Delete и удаление выбранного объекта
        if (!selectedObject.expired() && ImGui::IsKeyPressed(ImGuiKey_Delete)) {
            auto lockedObj = selectedObject.lock();
            if (lockedObj->parent.expired()) {
                Logger::LogErr("Это рут, его нельзя удалить!");
            }
            else {
                CommandHistory::ExecuteCommand(std::make_unique<HierarchyDeleteObjectCommand>(lockedObj));
                lockedObj->Delete();
            }
            selectedObject.reset();  // Сбрасываем выбранный объект после удаления
        }
    }
    ImGui::End();
}
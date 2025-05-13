#include <Editor/Components/Hierarchy.hpp>
#include <Engine/Core/UniqueID.hpp>
#include <Engine/Components/UI/Button.hpp>
#include <Engine/Components/Controller/Controller.hpp>
#include <Engine/Components/Camera/Camera.hpp>
#include <Engine/Components/2D/Image.hpp>
#include <Engine/Scene/SceneManager.hpp>
#include <ImGUI/ImGUI.hpp>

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

bool Hierarchy::RecursiveVisit(std::shared_ptr<GameObject> go) {
    //ImGui::Indent(2);
    size_t ind{ 1 };
    for (const auto& u : go->GetChildren()) {
        if (!u) continue;

        // Проверяем, есть ли у объекта дети
        bool hasChildren = !u->GetChildren().empty();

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

        // Проверяем, была ли нажата правая кнопка мыши на этой кнопке
            if (ImGui::IsItemClicked(ImGuiMouseButton_Right)) {
                ImGui::OpenPopup(std::format("{}##{}", "game_object_options", u->GetUUID()).c_str());
            }

        // Отображаем контекстное меню
        if (ImGui::BeginPopup(std::format("{}##{}", "game_object_options", u->GetUUID()).c_str())) {
            if (ImGui::MenuItem("Copy")) {
                u->Copy();
                //auto go = GameObject::Create(u->GetName() + "-copy");
                //go->SetActive(u->GetActive());
                //go->SetParent(u->GetParent());
                //for (auto& pair : u->GetComponentsRef()) {
                //    auto new_comp = go->AddComponent(pair.first);
                //    Type::GetType(*new_comp).FromJson(Type::GetType(*pair.second).ToJson());
                //}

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
                    if (ind >= grabIndex) payloadObject->SetNewPositionInParent(ind - 1);
                    else                  payloadObject->SetNewPositionInParent(ind);
                }
                else
                {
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
            if (RecursiveVisit(u)) return true;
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
        
        //if (scene->IsSecure()) continue;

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
                    payloadObject->SetNewPositionInParent(0);
                }
                else
                {
                    payloadObject->SetParent(scene->GetRoot());
                    payloadObject->SetNewPositionInParent(0);
                }
            }
            ImGui::EndDragDropTarget();
        }

        // Если корневой узел открыт, рекурсивно обрабатываем его дочерние элементы
        if (root_open) {
            RecursiveVisit(scene->GetRoot());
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
                lockedObj->Delete();
            }
            selectedObject.reset();  // Сбрасываем выбранный объект после удаления
        }
    }
    ImGui::End();
}
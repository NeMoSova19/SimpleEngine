#include <Editor/Components/Hierarchy.hpp>
#include <Engine/System/UniqueID.hpp>
#include <Engine/Components/UI/Button.hpp>
#include <Engine/Components/Controller.hpp>
#include <Engine/Components/Camera.hpp>
#include <Engine/Components/2D/Drawers.hpp>
#include <Engine/System/SceneManager.hpp>
#include <ImGUI/ImGUI.hpp>

void Hierarchy::Awake() {
	//IsActive = false;
}

//void Hierarchy::RecursiveVisit(std::shared_ptr<GameObject> go) {
//	ImGui::Indent(10);
//	for (const auto& u : go->children) {
//		if (!u) continue;
//
//		if (ImGui::Selectable(std::format("{}##{}", u->name.string(), u->id).c_str(), !selectedObject.expired() && selectedObject.lock() == u)) {
//			selectedObject = u;  // Запоминаем выбранный объект
//		}
//
//		if (ImGui::BeginDragDropSource()) {
//			ImGui::SetDragDropPayload("DND_GAMEOBJECT", &u, sizeof(std::shared_ptr<GameObject>));
//			ImGui::EndDragDropSource();
//		}
//
//		if (ImGui::BeginDragDropTarget()) {
//			if (const ImGuiPayload* payload = ImGui::AcceptDragDropPayload("DND_GAMEOBJECT")) {
//				auto payloadObject = *static_cast<std::shared_ptr<GameObject>*>(payload->Data);
//
//				payloadObject->SetParent(u);
//				ImGui::EndDragDropTarget();
//				break;
//			}
//			ImGui::EndDragDropTarget();
//		}
//
//		// Рекурсивный вызов для дочерних объектов
//		RecursiveVisit(u);
//	}
//	ImGui::Unindent(10);
//}
//
//
//
//void Hierarchy::OnGUI() {
//	ImGui::Begin("Hierarchy", nullptr, ImGuiWindowFlags_AlwaysVerticalScrollbar);
//
//	// Открытие контекстного меню при ПКМ на пустом пространстве
//	if (ImGui::BeginPopupContextWindow("ContextMenu", ImGuiPopupFlags_MouseButtonRight)) {
//		if (ImGui::MenuItem("Create empty")) {
//			auto go = GameObject::Create(UID::Generate());
//			go->transform->SetSize({ 100, 100 });
//		}
//		if (ImGui::MenuItem("Create button")) {
//			auto go = GameObject::Create(UID::Generate());
//			go->transform->SetSize({ 100, 100 });
//			go->AddComponent<Button>();
//			go->AddComponent<Image>()->SetColor(RGBA::Random());
//		}
//		if (ImGui::MenuItem("Create image")) {
//			auto go = GameObject::Create(UID::Generate());
//			go->transform->SetSize({ 100, 100 });
//			go->AddComponent<Image>()->SetColor(RGBA::Random());
//		}
//		if (ImGui::MenuItem("Create camera")) {
//			auto go = GameObject::Create(UID::Generate());
//			go->AddComponent<Camera>();
//			go->AddComponent<ControllerWASD>();
//		}
//		ImGui::EndPopup();
//	}
//
//	ImGui::Selectable("Root", true);
//	if (ImGui::BeginDragDropTarget()) {
//		if (const ImGuiPayload* payload = ImGui::AcceptDragDropPayload("DND_GAMEOBJECT")) {
//			auto payloadObject = *static_cast<std::shared_ptr<GameObject>*>(payload->Data);
//
//			payloadObject->SetParent(GameObject::_Root);
//		}
//		ImGui::EndDragDropTarget();
//	}
//
//	RecursiveVisit(GameObject::_Root);
//
//	ImVec2 contentRegion = ImGui::GetContentRegionAvail(); // Получаем доступное пространство
//	ImGui::Dummy(ImVec2(contentRegion.x, contentRegion.y)); // Заполняем оставшееся пространство
//
//	if (ImGui::BeginDragDropTarget()) {
//		if (const ImGuiPayload* payload = ImGui::AcceptDragDropPayload("DND_GAMEOBJECT")) {
//			auto payloadObject = *static_cast<std::shared_ptr<GameObject>*>(payload->Data);
//
//			payloadObject->SetParent(GameObject::_Root);
//		}
//		ImGui::EndDragDropTarget();
//	}
//
//	// Проверка нажатия клавиши Delete и удаление выбранного объекта
//	if (!selectedObject.expired() && ImGui::IsKeyPressed(ImGuiKey_Delete)) {
//		auto lockedObj = selectedObject.lock();
//		lockedObj->Delete();
//		selectedObject.reset();  // Сбрасываем выбранный объект после удаления
//	}
//
//	ImGui::End();
//}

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

        if (ImGui::IsItemClicked()) {
            selectedObject = u;  // Запоминаем выбранный объект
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
            if (RecursiveVisit(u)) return true;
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

        bool root_open = ImGui::TreeNodeEx(
            std::to_string(i++).c_str(),
            ImGuiTreeNodeFlags_DefaultOpen | ImGuiTreeNodeFlags_OpenOnArrow | ImGuiTreeNodeFlags_SpanAvailWidth,
            scene->GetName().c_str()
        );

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
    ImGui::Begin("Hierarchy");

    // Открытие контекстного меню при ПКМ на пустом пространстве
    if (ImGui::BeginPopupContextWindow("ContextMenu", ImGuiPopupFlags_MouseButtonRight)) {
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

    VisitScenes();

    //// Добавляем невидимый элемент для захвата Drag and Drop в пустом пространстве
    //ImVec2 contentRegion = ImGui::GetContentRegionAvail(); // Получаем доступное пространство
    //ImGui::Dummy(ImVec2(contentRegion.x, contentRegion.y)); // Заполняем оставшееся пространство
    //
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

    ImGui::End();
}
#include <Editor/Components/Hierarchy.hpp>
#include <Engine/System/UniqueID.hpp>
#include <Engine/Components/UI/Button.hpp>
#include <Engine/Components/Controller.hpp>
#include <Engine/Components/Camera.hpp>
#include <Engine/Components/2D/Drawers.hpp>
#include <ImGUI/ImGUI.hpp>

void Hierarchy::Awake() {
	IsActive = false;
}

// Выбранный объект для обработки нажатия Delete
std::weak_ptr<GameObject> selectedObject;

inline std::string Hierarchy::W2S(std::wstring const& str) const {
	return std::string(str.begin(), str.end());
}

void Hierarchy::RecursiveVisit(std::shared_ptr<GameObject> go, size_t spacesCnt) {
	std::string spaces(spacesCnt, ' ');
	for (const auto& u : go->children) {
		// Создаем строку с именем для отображения
		std::string nameWithIndent = spaces + (std::string)u->name;

		if (ImGui::Selectable(nameWithIndent.c_str(), !selectedObject.expired() && selectedObject.lock() == u)) {
			selectedObject = u;  // Запоминаем выбранный объект
		}

		if (ImGui::BeginDragDropSource()) {
			ImGui::SetDragDropPayload("DND_GAMEOBJECT", &u, sizeof(std::shared_ptr<GameObject>));
			ImGui::EndDragDropSource();
		}

		if (ImGui::BeginDragDropTarget()) {
			if (const ImGuiPayload* payload = ImGui::AcceptDragDropPayload("DND_GAMEOBJECT")) {
				auto payloadObject = *static_cast<std::shared_ptr<GameObject>*>(payload->Data);

				payloadObject->SetParent(u);
			}
			ImGui::EndDragDropTarget();
		}

		// Рекурсивный вызов для дочерних объектов
		RecursiveVisit(u, spacesCnt + 1);
	}
}



void Hierarchy::OnGUI() {
	ImGui::Begin("Hierarchy", nullptr, ImGuiWindowFlags_AlwaysVerticalScrollbar);

	// Открытие контекстного меню при ПКМ на пустом пространстве
	if (ImGui::BeginPopupContextWindow("ContextMenu", ImGuiPopupFlags_MouseButtonRight)) {
		if (ImGui::MenuItem("Create empty")) {
			auto go = GameObject::Create(UID::Generate());
			go->transform->SetSize({ 100, 100 });
		}
		if (ImGui::MenuItem("Create button")) {
			auto go = GameObject::Create(UID::Generate());
			go->transform->SetSize({ 100, 100 });
			go->AddComponent<Button>();
			go->AddComponent<Image>()->SetColor(RGBA::Random());
		}
		if (ImGui::MenuItem("Create image")) {
			auto go = GameObject::Create(UID::Generate());
			go->transform->SetSize({ 100, 100 });
			go->AddComponent<Image>()->SetColor(RGBA::Random());
		}
		if (ImGui::MenuItem("Create camera")) {
			auto go = GameObject::Create(UID::Generate());
			go->AddComponent<Camera>();
			go->AddComponent<ControllerWASD>();
		}
		ImGui::EndPopup();
	}

	(ImGui::Selectable("Root", true));
	if (ImGui::BeginDragDropTarget()) {
		if (const ImGuiPayload* payload = ImGui::AcceptDragDropPayload("DND_GAMEOBJECT")) {
			auto payloadObject = *static_cast<std::shared_ptr<GameObject>*>(payload->Data);

			payloadObject->SetParent(GameObject::_Root);
		}
		ImGui::EndDragDropTarget();
	}
	RecursiveVisit(GameObject::_Root, 1);

	// Проверка нажатия клавиши Delete и удаление выбранного объекта
	if (!selectedObject.expired() && ImGui::IsKeyPressed(ImGui::GetKeyIndex(ImGuiKey_Delete))) {
		auto lockedObj = selectedObject.lock();
		lockedObj->Delete();
		selectedObject.reset();  // Сбрасываем выбранный объект после удаления
	}

	ImGui::End();
}
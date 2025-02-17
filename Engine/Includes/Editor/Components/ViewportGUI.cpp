#include "ViewportGUI.hpp"
#include <Engine/Serialization/Object.hpp>
#include <ImGUI/ImGUI.hpp>
#include <Engine/Window/Windower.hpp>
#include <Engine/Events/MouseModule.hpp>
#include <Editor/Components/Hierarchy.hpp>
#include <Editor/Components/OverViewPortGUI.hpp>

void ViewportGUI::Awake()
{
}

std::shared_ptr<GameObject> ABCDE(std::shared_ptr<GameObject> obj, std::vector<std::shared_ptr<GameObject>> const& objects) {
	if (!obj) {
		return objects.back();
	}
	if (objects.size() == 1) return objects.front();
	for(auto it = objects.rbegin(); it != objects.rend(); it++)
	{
		if (*it == obj) {
			auto it_next = it;
			it_next++;
			if (it_next != objects.rend()) return *it_next;
		}
	}
	return objects.back();
}

void ViewportGUI::OnGUI()
{
	ImGui::Begin("GameWindow");
	{
		auto& viewport = Windower::GetViewPort();
		auto tex = (ImTextureID)viewport.getTexture().getNativeHandle();
		ImGui::BeginChild("GameRender");

		ImVec2 wsize = ImGui::GetWindowSize();
		auto sceneSize = Windower::GetViewPort().getSize();
		ImGui::Image(tex, wsize, ImVec2(0, 1), ImVec2(1, 0));

		if (sceneSize.x != wsize.x || sceneSize.y != wsize.y) {
			if (!ImGui::IsMouseDown(ImGuiMouseButton_Left))
				Windower::GetViewPort().create(wsize.x, wsize.y);
		}
		auto p = ImGui::GetWindowPos();
		viewport.pos = { p.x, p.y };
		ImGui::EndChild();

		if (!OverViewPortGUI::physicsActive && !OverViewPortGUI::pause) {
			if (ImGui::IsItemClicked(ImGuiMouseButton_Left)) {
				auto objects = MouseModule::CastPointer();
				if (!objects.empty()) {
					Hierarchy::selectedObject = ABCDE(Hierarchy::selectedObject.lock(), objects);
				}
				else {
					Hierarchy::selectedObject.reset();
				}

			}

			if (!Hierarchy::selectedObject.expired()) {
				std::shared_ptr<GameObject> object = Hierarchy::selectedObject.lock();

				Vector2 topLeft = object->transform->GetGlobalPosition(Transform::Point::LU);
				Vector2 bottomRight = object->transform->GetGlobalPosition(Transform::Point::RD);

				topLeft = Camera::GetActiveCamera()->WorldToScreen(topLeft);
				bottomRight = Camera::GetActiveCamera()->WorldToScreen(bottomRight);

				topLeft += viewport.pos;
				bottomRight += viewport.pos;

				//ImGui::GetForegroundDrawList()->AddCircleFilled({ topLeft.x, topLeft.y }, 6, ImGui::GetColorU32({ 1,0,0,1 }), 0);
				//ImGui::GetForegroundDrawList()->AddCircleFilled({ topLeft.x, bottomRight.y }, 6, ImGui::GetColorU32({ 1,0,0,1 }), 0);
				//ImGui::GetForegroundDrawList()->AddCircleFilled({ bottomRight.x, bottomRight.y }, 6, ImGui::GetColorU32({ 1,0,0,1 }), 0);
				//ImGui::GetForegroundDrawList()->AddCircleFilled({ bottomRight.x, topLeft.y }, 6, ImGui::GetColorU32({ 1,0,0,1 }), 0);
				ImGui::GetForegroundDrawList()->AddLine({ topLeft.x, topLeft.y }, { topLeft.x, bottomRight.y }, ImGui::GetColorU32({ 0,0,0,1 }), 3);
				ImGui::GetForegroundDrawList()->AddLine({ topLeft.x, bottomRight.y }, { bottomRight.x, bottomRight.y }, ImGui::GetColorU32({ 0,0,0,1 }), 3);
				ImGui::GetForegroundDrawList()->AddLine({ bottomRight.x, bottomRight.y }, { bottomRight.x, topLeft.y }, ImGui::GetColorU32({ 0,0,0,1 }), 3);
				ImGui::GetForegroundDrawList()->AddLine({ bottomRight.x, topLeft.y }, { topLeft.x, topLeft.y }, ImGui::GetColorU32({ 0,0,0,1 }), 3);

			}
		}
	}
	ImGui::End();
}

void ViewportGUI::OnDestroy()
{
}

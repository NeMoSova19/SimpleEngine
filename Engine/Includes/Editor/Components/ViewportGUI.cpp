#include "ViewportGUI.hpp"
#include <Engine/Serialization/Object.hpp>
#include <ImGUI/ImGUI.hpp>
#include <Engine/Window/Windower.hpp>

void ViewportGUI::Awake()
{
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
	}
	ImGui::End();
}

void ViewportGUI::OnDestroy()
{
}

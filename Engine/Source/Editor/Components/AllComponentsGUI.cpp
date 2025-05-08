#include <Editor/Components/AllComponentsGUI.hpp>
#include <Engine/Serialization/StaticClassInfo.hpp>
#include <ImGUI/ImGUI.hpp>

void AllComponentsGUI::Awake()
{
	//IsActive = false;
}

void AllComponentsGUI::OnGUI()
{
	if (ImGui::Begin("All components", 0, ImGuiWindowFlags_AlwaysVerticalScrollbar)) {

		for (auto& [key, value] : StaticClassInfo::GetTypeRegistry()) {
			ImGui::Text(value->name.c_str());
			ImGui::SameLine();
			ImGui::TextColored({ 0,1,0,1 }, value->is_component ? "Component" : "");
		}

	}

	ImGui::End();
}

void AllComponentsGUI::OnDestroy()
{
}

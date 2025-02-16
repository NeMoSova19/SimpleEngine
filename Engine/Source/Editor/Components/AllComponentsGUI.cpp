#include <Editor/Components/AllComponentsGUI.hpp>
#include <Engine/Serialization/Object.hpp>
#include <ImGUI/ImGUI.hpp>

void AllComponentsGUI::Awake()
{
	//IsActive = false;
}

void AllComponentsGUI::OnGUI()
{
	if (ImGui::Begin("All components", 0, ImGuiWindowFlags_AlwaysVerticalScrollbar)) {

		for (auto& [key, value] : StaticClassInfo::typeRegistry) {
			ImGui::Text(value->name.c_str());
			ImGui::SameLine();
			ImGui::TextColored({ 0,1,0,1 }, value->isComponent ? "Component" : "");
		}

	}

	ImGui::End();
}

void AllComponentsGUI::OnDestroy()
{
}

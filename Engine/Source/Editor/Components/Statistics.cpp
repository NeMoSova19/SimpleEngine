#include <Editor/Components/Statistics.hpp>
#include <Engine/System/GameObject.hpp>
#include <Engine/System/Time.hpp>
#include <ImGUI/ImGUI.hpp>
#include <format>


void Statistics::OnGUI() {
	ImGui::Begin("Statistics", 0, ImGuiWindowFlags_AlwaysAutoResize);

	ImGui::Text(std::format("Update average {:.3} ms/frame", updateTime.GetUpdateTimeNow().count() / 1000000.f).c_str());
	ImGui::Text(std::format("Update average {} FPS", updateTime.GetFpsNow()).c_str());

	ImGui::NewLine();

	ImGui::Text(std::format("Fixed  average {:.3} ms/frame", fixedUpdateTime.GetUpdateTimeNow().count() / 1000000.f).c_str());
	ImGui::Text(std::format("Fixed  average {} FPS", fixedUpdateTime.GetFpsNow()).c_str());

	ImGui::NewLine();

	ImGui::End();
}
#include <Engine/Components/Editor/Statistics.hpp>
#include <Engine/Components/Editor/Console.hpp>
#include <Engine/Components/Editor/Hierarchy.hpp>
#include <Engine/Components/Editor/ProfilerGUI.hpp>
#include <Engine/System/Time.hpp>
#include <format>


void Statistics::OnGUI() {
	ImGuiIO& io = ImGui::GetIO();

	ImGui::Begin("Statistics", 0, ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_AlwaysAutoResize);                          // Create a window called "Hello, world!" and append into it.

	ImGui::SetWindowPos(ImVec2(0.f, 0.f));

	ImGui::Text(std::format("Update average {:.3} ms/frame", updateTime.GetUpdateTimeNow().count() / 1000000.f).c_str());
	ImGui::Text(std::format("Update average {} FPS", updateTime.GetFpsNow()).c_str());

	ImGui::NewLine();

	ImGui::Text(std::format("Fixed  average {:.3} ms/frame", fixedUpdateTime.GetUpdateTimeNow().count() / 1000000.f).c_str());
	ImGui::Text(std::format("Fixed  average {} FPS", fixedUpdateTime.GetFpsNow()).c_str());

	ImGui::NewLine();

	if (GameObject::_Root->HasComponent<ProfilerGUI>()) {
		ImGui::Checkbox("Profiler", &GameObject::_Root->GetComponent<ProfilerGUI>()->IsActive);
	}
	if (GameObject::_Root->HasComponent<Console>()) {
		ImGui::Checkbox("Console", &GameObject::_Root->GetComponent<Console>()->IsActive);
	}
	if (GameObject::_Root->HasComponent<Hierarchy>()) {
		ImGui::Checkbox("Hierarchy", &GameObject::_Root->GetComponent<Hierarchy>()->IsActive);
	}

	ImGui::End();
}
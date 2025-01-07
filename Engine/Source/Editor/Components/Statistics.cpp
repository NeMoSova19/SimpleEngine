#include <Editor/Components/AllComponentsGUI.hpp>
#include <Editor/Components/FileManagerGUI.hpp>
#include <Editor/Components/ProfilerGUI.hpp>
#include <Editor/Components/Statistics.hpp>
#include <Editor/Components/Hierarchy.hpp>
#include <Editor/Components/AudioGUI.hpp>
#include <Editor/Components/Console.hpp>
#include <Engine/System/GameObject.hpp>
#include <Engine/System/Time.hpp>
#include <ImGUI/ImGUI.hpp>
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
	if (GameObject::_Root->HasComponent<Hierarchy>()) {
		ImGui::Checkbox("FileManager", &GameObject::_Root->GetComponent<FileManagerGUI>()->IsActive);
	}
	if (GameObject::_Root->HasComponent<AudioGUI>()) {
		ImGui::Checkbox("Audio", &GameObject::_Root->GetComponent<AudioGUI>()->IsActive);
	}
	if (GameObject::_Root->HasComponent<AllComponentsGUI>()) {
		ImGui::Checkbox("Components", &GameObject::_Root->GetComponent<AllComponentsGUI>()->IsActive);
	}

	ImGui::End();
}
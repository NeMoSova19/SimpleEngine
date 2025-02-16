#include <Editor/Components/Statistics.hpp>
#include <Engine/System/GameObject.hpp>
#include <Engine/System/Time.hpp>
#include <ImGUI/ImGUI.hpp>
#include <windows.h>
#include <psapi.h>
#include <format>

size_t GetProcessPrivateMemoryUsage() {
	static PROCESS_MEMORY_COUNTERS_EX pmc;
	static auto cp{ GetCurrentProcess() };

	if (GetProcessMemoryInfo(cp, (PROCESS_MEMORY_COUNTERS*)(&pmc), sizeof(pmc))) {
		return pmc.PrivateUsage;
	}
	return 0;
}

void Statistics::OnGUI() {
	if(ImGui::Begin("Statistics", 0, ImGuiWindowFlags_AlwaysAutoResize)){

		ImGui::Text(std::format("Update average {:.3} ms/frame", updateTime.GetUpdateTimeNow().count() / 1000000.f).c_str());
		ImGui::Text(std::format("Update average {} FPS", updateTime.GetFpsNow()).c_str());

		ImGui::NewLine();

		ImGui::Text(std::format("Fixed  average {:.3} ms/frame", fixedUpdateTime.GetUpdateTimeNow().count() / 1000000.f).c_str());
		ImGui::Text(std::format("Fixed  average {} FPS", fixedUpdateTime.GetFpsNow()).c_str());

		ImGui::NewLine();

		size_t s = GetProcessPrivateMemoryUsage();
		ImGui::Text(std::format("Memory usage {:>4}mb {:>4}kb", s / 1024 / 1024, (s / 1024) % 1024).c_str());

		ImGui::NewLine();

	}
	ImGui::End();
}
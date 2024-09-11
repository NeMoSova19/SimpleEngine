#include <Editor/EditorSettings.hpp>
#include <fstream>


void EditorSettings::Init()
{
	std::ifstream input("EditorSettings.json");

	if (input.is_open()) {
		input >> settings;
	}
	input.close();
}

void EditorSettings::Update()
{
	std::ofstream input("EditorSettings.json");

	input << settings;
	input.close();
}

std::vector<std::filesystem::path> EditorSettings::AllProjects()
{
	std::vector<std::filesystem::path> projs;
	for (auto u : settings["AllProjects"]) {
		std::wstring wstr{};
		for (auto c : u) {
			wstr += wchar_t(c);
		}
		projs.emplace_back(wstr);
	}
	return projs;
}

std::filesystem::path EditorSettings::StandartPathToProjectsFolder()
{
	return settings["StandartPathToProjectsFolder"];
}

void EditorSettings::AddProject(std::wstring path)
{
	settings["AllProjects"].push_back(path);
}

void EditorSettings::DeleteProject(std::wstring path)
{
	size_t index{ size_t(-1)};
	for (size_t i = 0; i < settings["AllProjects"].size(); i++)
	{
		std::wstring wstr{};
		for (auto c : settings["AllProjects"][i]) {
			wstr += wchar_t(c);
		}
		if (wstr == path) {
			index = i;
			break;
		}
	}
	if (index != -1) {
		settings["AllProjects"].erase(index);
	}
}

void EditorSettings::SelectProject(std::wstring path)
{
	selectedProject = path;
}

std::filesystem::path EditorSettings::SelectedProject()
{
	return selectedProject;
}

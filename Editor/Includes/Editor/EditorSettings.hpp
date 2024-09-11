#pragma once
#include <string>
#include <filesystem>
#include <iostream>
#include <vector>
#include <nlohmann/json.hpp>

using Json = nlohmann::json;

// находится в файлах редактора
struct EditorSettings {
	static void Init();
	static void Update();
	static std::vector<std::filesystem::path> AllProjects();
	static std::filesystem::path StandartPathToProjectsFolder();

	static void AddProject(std::wstring);
	static void DeleteProject(std::wstring);

	static void SelectProject(std::wstring);
	
	static std::filesystem::path SelectedProject();
	
private:
	static inline std::filesystem::path selectedProject;
	static inline Json settings;
};
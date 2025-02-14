#pragma once
#include <Engine/System/Component.hpp>
#include <Editor/ProjectData.hpp>
#include <set>

struct SelecterGUI : public virtual GraphicComponent {
	void Awake() override;

	void OnGUI() override;

	void SaveProjectsFile();

private:
	std::set<std::string> projects;

	std::unordered_map<std::string, ProjectData> projectData;

	CLASSREGISTER1(SelecterGUI)
	DEFINEVAR(SelecterGUI, projects)
	CLASSREGISTER2()
};


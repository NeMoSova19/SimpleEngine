#pragma once
#include <Engine/Serialization/Object.hpp>
#include <Engine/Serialization/Type.hpp>
#include <Editor/ProjectData.hpp>
#include <Engine/Localization/Text.hpp>
#include <filesystem>
#include <list>

namespace fs = std::filesystem;

struct ProjectData {
	void LoadProject(fs::path const& path);
	void SaveProject();

	// serialized
	Text name{"none"};
	Text date;
	size_t minVersion{ 0 };
	std::list<fs::path> loadedScenes;

	// not serialized
	fs::path path; 
	bool isSaved{ false };

	CLASSREGISTER1(ProjectData)
	DEFINEVAR(ProjectData, name)
	DEFINEVAR(ProjectData, date)
	DEFINEVAR(ProjectData, minVersion)
	DEFINEVAR(ProjectData, loadedScenes)
	CLASSREGISTER2(ProjectData)
};

extern ProjectData projectData;
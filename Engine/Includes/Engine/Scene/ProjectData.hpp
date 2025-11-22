#pragma once
#include <Engine/Serialization/Serialization.hpp>
#include <Engine/Localization/Text.hpp>
#include <Engine/Scene/ProjectData.hpp>
#include <filesystem>
#include <list>
#include <Engine/Settings.hpp>

namespace fs = std::filesystem;

struct ENGINE_API ProjectData {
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
	DEFINEVAR(name)
	DEFINEVAR(date)
	DEFINEVAR(minVersion)
	DEFINEVAR(loadedScenes)
	CLASSREGISTER2
};

extern ENGINE_API ProjectData projectData;
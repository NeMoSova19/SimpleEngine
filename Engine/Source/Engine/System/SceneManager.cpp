#include <Engine/System/SceneManager.hpp>
#include <Editor/ProjectData.hpp>

const std::list<std::shared_ptr<Scene>>& SceneManager::GetScenes()
{
	return scenes;
}

std::shared_ptr<Scene> SceneManager::GetLastScene()
{
	if (scenes.empty()) return nullptr;
	return scenes.back();
}

void SceneManager::Save()
{
	projectData.SaveProject();
	for (auto& u : scenes) {
		if (!u->IsSecure())
			u->Save();
	}
}

void SceneManager::Reload()
{
	for (auto& u : scenes) {
		if (!u->IsSecure())
			u->Reload();
	}
}

void SceneManager::CreateNewScene(Text name, bool security)
{
	auto scene = scenes.emplace_back(new Scene(name));
	scene->isSecure = security;
	projectData.loadedScenes.emplace_back(scene->filePath);
}

void SceneManager::LoadScene(fs::path const& path)
{
	scenes.emplace_back(new Scene(path));
	//projectData.loadedScenes.emplace_back(path);
}

void SceneManager::UnloadScene(fs::path const& path)
{
	{
		std::list<std::shared_ptr<Scene>>::iterator it;
		for (it = scenes.begin(); it != scenes.end(); it++)
		{
			if ((*it)->filePath == path) break;
		}
		scenes.erase(it);
	}
	{
		std::list<fs::path>::iterator it;
		for (it = projectData.loadedScenes.begin(); it != projectData.loadedScenes.end(); it++)
		{
			if ((*it) == path) break;
		}
		projectData.loadedScenes.erase(it);
	}
}

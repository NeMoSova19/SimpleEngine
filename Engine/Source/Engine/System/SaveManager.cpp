#include <Engine/FileManager/ResourceManager.hpp>
#include <Engine/System/SceneManager.hpp>
#include <Engine/System/SaveManager.hpp>
#include <Engine/System/Logger.hpp>
#include <Editor/ProjectData.hpp>
#include <filesystem>


namespace fs = std::filesystem;

void SaveLevel(fs::path path) {

}

void LoadLevel(fs::path path) {

}

void SaveManager::Save()
{
	//for (auto& level : SceneManager::GetScenes()) {
	//	level->Save();
	//}
	//fs::path path = ResourceManager::CreateFile("");
}

void SaveManager::Load()
{
}

void SaveManager::TempSave()
{
}

void SaveManager::TempLoad()
{
}

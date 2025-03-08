#include <Engine/FileManager/FileManager.hpp>
#include <Engine/Scene/SceneManager.hpp>
#include <Engine/System/SaveManager.hpp>
#include <Engine/Debug/Logger.hpp>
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
	//fs::path path = ResourceManager::CreateFileM("");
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

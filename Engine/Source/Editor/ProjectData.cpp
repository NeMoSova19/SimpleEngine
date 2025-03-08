#include <Engine/FileManager/FileManager.hpp>
#include <Engine/Scene/SceneManager.hpp>
#include <Editor/ProjectData.hpp>
#include <nlohmann/json.hpp>
#include <fstream>

using Json = nlohmann::json;

void ProjectData::LoadProject(fs::path const& path)
{
	this->path = path;
    std::ifstream f(path);
    try {
        Json data = Json::parse(f);
        Type::GetType(*this).FromJson(data);
    }
    catch (...) {}
    for (auto& u : loadedScenes) {
        SceneManager::LoadScene(u);
    }
    f.close();
}

void ProjectData::SaveProject()
{
    auto _path = ResourceManager::CreateFileM(path);
    std::ofstream f(_path);
    Json data = Type::GetType(*this).ToJson();
    f << data;
    f.close();
}


ProjectData projectData{};
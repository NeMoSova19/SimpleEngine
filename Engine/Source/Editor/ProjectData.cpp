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
        Typer::Get<ProjectData>()._from_json(dynamic_cast<Object*>(this), data, 0);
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
    Json data = Typer::Get<ProjectData>()._to_json(dynamic_cast<Object*>(this), 0);
    f << data;
    f.close();
}


ProjectData projectData{};
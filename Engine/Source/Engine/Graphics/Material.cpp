#include <Engine/Graphics/Material.hpp>
#include <Engine/FileManager/FileManager.hpp>
#include <Engine/Debug/Logger.hpp>

void Material::Bind()
{
}

std::shared_ptr<Material> Material::Create()
{
    return std::shared_ptr<Material>(new Material);
}

void Material::LoadFromFile()
{
    std::string raw = ResourceManager::AtomicFileRead(GetPath());
    Json data;
    
    try {
        data = Json::parse(raw);
    }
    catch (...) {
        Logger::LogErrLST("Json parse Material file error");
        return;
    }

    if (data.contains("shader")) {
        shader = FileObject::LoadFileObject<Shader>(data["shader"]);
    }
    if (data.contains("texture")) {
        texture = FileObject::LoadFileObject<GPUTexture>(data["texture"]);
    }
}

void Material::SaveToFile()
{
    Json data;
    data["shader"] = shader ? shader->GetPath() : "";
    data["texture"] = texture ? texture->GetPath() : "";

    ResourceManager::AtomicFileWrite(GetPath(), [&](std::ofstream& os) 
        {
            os << data;
        });
}


void Material::inspectorViewPtr(Type& var, std::string name, size_t id)
{
    std::shared_ptr<SharedObject_> obj = var.CastToSharedObject();
    std::shared_ptr<Material> fileObj = std::dynamic_pointer_cast<Material>(obj);
    size_t ptr_id = var.GetAddress();

    if (fileObj)
    {
        if (ImGui::Button(std::format("{}##{}", fileObj->GetPath().filename().string(), ptr_id).c_str())) {
            ImGui::OpenPopup(std::format("Select object [{}]##{}", var.type->pointer_type_name, ptr_id).c_str());
        }
    }
    else
    {
        if (ImGui::Button(std::format("None [{}]##{}", var.type->pointer_type_name, ptr_id).c_str())) {
            ImGui::OpenPopup(std::format("Select object [{}]##{}", var.type->pointer_type_name, ptr_id).c_str());
        }
    }

    if (ImGui::BeginPopupModal(std::format("Select object [{}]##{}", var.type->pointer_type_name, ptr_id).c_str(), NULL, ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoSavedSettings)) {

        ImGui::BeginChild(std::format("ObjectList", ptr_id).c_str(), ImVec2(400, 300), true);
        if (ImGui::Button(std::format("None", ptr_id).c_str())) {
            var.ResetShared();
            ImGui::EndChild();
            ImGui::CloseCurrentPopup();
            ImGui::EndPopup();
            return;
        }

        // сделать кеш результатов и пересчитывать при обновлении файловой системы
        ResourceManager::IterateOverAllProjectFiles(".material",
            [&](fs::path p)
            {
                if (ImGui::Button(std::format("{}##{}", p.string(), ptr_id).c_str())) {
                    var.ResetShared(FileObject::LoadFileObject<Material>(p));
                    ImGui::CloseCurrentPopup();
                }
            }
        );

        ImGui::EndChild();

        if (ImGui::Button("Close")) {
            ImGui::CloseCurrentPopup();
        }

        ImGui::EndPopup();
    }
}
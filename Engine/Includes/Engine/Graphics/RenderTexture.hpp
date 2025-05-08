#pragma once
#include <Engine/Graphics/RenderTarget.hpp>
#include <GL/glew.h>

// Класс RenderTexture наследует RenderTarget и реализует рендеринг в текстуру через FBO
class RenderTexture : public RenderTarget, public FileObject {
public:
    static std::shared_ptr<RenderTexture> Create();
    static std::shared_ptr<RenderTexture> Create(Vector2i size);
    ~RenderTexture();

    bool Bind(bool active = true) const override;
    bool BindAsRenderTarget(bool active = true) override;

    virtual void Resize(Vector2i newSize);
    Vector2i constexpr GetSize() const override;

private:
    //unsigned int texture;  // Текстура, к которой привязан FBO
    unsigned int rbo;      // Renderbuffer для глубины и стэнсила (опционально)

    // Вспомогательная функция для выделения памяти для текстуры и renderbuffer
    void AllocateStorage();
    RenderTexture();
    RenderTexture(Vector2i size);
    
protected:
    Vector2i size;

    void LoadFromFile(Json data) override;
    void SaveToFile(std::ofstream&) override;





    CLASSREGISTER1(RenderTexture)
    ADDBASES(RenderTexture, RenderTarget)
        type->inspectorViewPtr = [](Type& var, std::string name, size_t id) {
        std::shared_ptr<SharedObject_> obj = var.CastToSharedObject();
        std::shared_ptr<FileObject> fileObj = std::dynamic_pointer_cast<FileObject>(obj);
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

        if (ImGui::BeginPopupModal(std::format("Select object [{}]##{}", var.type->pointer_type_name, ptr_id).c_str(), NULL, ImGuiWindowFlags_AlwaysAutoResize)) {

            ImGui::BeginChild(std::format("ObjectList", ptr_id).c_str(), ImVec2(400, 300), true);
            if (ImGui::Button(std::format("None", ptr_id).c_str())) {
                var.ResetShared();
                ImGui::EndChild();
                ImGui::CloseCurrentPopup();
                ImGui::EndPopup();
                return;
            }

            // сделать кеш результатов и пересчитывать при обновлении файловой системы
            ResourceManager::IterateOverAllProjectFiles(".rtex",
                [&](fs::path p)
                {
                    if (ImGui::Button(std::format("{}##{}", p.string(), ptr_id).c_str())) {
                        var.ResetShared(FileObject::LoadFileObject<RenderTexture>(p));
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

        ImGui::NextColumn();
        };
    CLASSREGISTER2(RenderTexture)
};

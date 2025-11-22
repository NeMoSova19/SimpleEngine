#include <Engine/Graphics/RenderTarget.hpp>
#include <Engine/Graphics/RenderTexture.hpp>
#include <GL/glew.h>


void RenderTarget::Clear(RGBA const& color) const
{
    glBindFramebuffer(GL_FRAMEBUFFER, fbo);

    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
    glDepthMask(GL_TRUE);
    glStencilMask(0xFF);

    glClearColor(color.r, color.g, color.b, color.a);
    //glDepthRange(0.0, 1.0);
    glClearDepth(1.0);
    glClearStencil(0);

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
}


void RenderTarget::SetViewport(Viewport const& view)
{
    viewport = view;
}

void RenderTarget::ResetViewport()
{
    viewport = Viewport();
}

Viewport RenderTarget::GetViewport() const
{
    return viewport;
}

unsigned int RenderTarget::GetFBO() const
{
    return fbo;
}

void RenderTarget::InspectorViewPtr(Type& var, std::string name, size_t id)
{
    std::shared_ptr<SharedObject_> obj = var.CastToSharedObject();
    std::shared_ptr<RenderTarget> rt = std::dynamic_pointer_cast<RenderTarget>(obj);
    size_t ptr_id = var.GetAddress();

    if (obj) {
        if (ImGui::Button(std::format("FBO = {} [{}]##{}", rt->fbo, var.type->pointer_type_name, ptr_id).c_str())) {
            ImGui::OpenPopup(std::format("Select object [{}]##{}", var.type->pointer_type_name, ptr_id).c_str());
        }
    }
    else {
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
};

//#include <Engine/Graphics/Material.hpp>
//#include <Engine/FileManager/FileManager.hpp>
//#include <Engine/Debug/Logger.hpp>
//
//void SetUniformForShader(unsigned int shader_id, std::string name, GLenum type, Type var)
//{
//    GLint loc = glGetUniformLocation(shader_id, name.c_str());
//    if (loc < 0) {
//        Logger::LogInfo("Uniform <{}> '{}' not found", var.type->type_name, name);
//        return;
//    }
//
//    switch (type) {
//    case GL_FLOAT: {
//        glUniform1f(loc, var.Get<GLfloat>());
//        break;
//    }
//    case GL_DOUBLE: {
//        glUniform1d(loc, var.Get<GLdouble>());
//        break;
//    }
//    case GL_FLOAT_VEC2: {
//        break;
//    }
//    case GL_FLOAT_VEC3: {
//        break;
//    }
//    case GL_FLOAT_VEC4: {
//        break;
//    }
//    case GL_INT:
//    case GL_BOOL: {
//        glUniform1i(loc, var.Get<GLfloat>());
//    }
//    case GL_INT_VEC2:
//    case GL_BOOL_VEC2: {
//        break;
//    }
//    case GL_INT_VEC3:
//    case GL_BOOL_VEC3: {
//        break;
//    }
//    case GL_INT_VEC4:
//    case GL_BOOL_VEC4: {
//        break;
//    }
//    case GL_UNSIGNED_INT: {
//        glUniform1ui(loc, var.Get<GLfloat>());
//    }
//    case GL_UNSIGNED_INT_VEC2:
//    case GL_UNSIGNED_INT_VEC3:
//    case GL_UNSIGNED_INT_VEC4: {
//        break;
//    }
//    case GL_FLOAT_MAT2:
//    case GL_FLOAT_MAT3:
//    case GL_FLOAT_MAT4:
//    case GL_FLOAT_MAT2x3:
//    case GL_FLOAT_MAT3x2:
//    case GL_FLOAT_MAT2x4:
//    case GL_FLOAT_MAT4x2:
//    case GL_FLOAT_MAT3x4:
//    case GL_FLOAT_MAT4x3: {
//        break;
//    }
//    default:
//        break;
//    }
//}
//
//Type CreateTypeForShader(GLenum type)
//{
//    switch (type) {
//    case GL_FLOAT: {
//        return Type::GetTypeTemp(GLfloat(0));
//    }
//    case GL_DOUBLE: {
//        return Type::GetTypeTemp(GLdouble(0));
//    }
//    case GL_FLOAT_VEC2: {
//        return Type::null;
//    }
//    case GL_FLOAT_VEC3: {
//        return Type::null;
//    }
//    case GL_FLOAT_VEC4: {
//        return Type::null;
//    }
//    case GL_INT:
//    case GL_BOOL: {
//        return Type::GetTypeTemp(GLint(0));
//    }
//    case GL_INT_VEC2:
//    case GL_BOOL_VEC2: {
//        return Type::null;
//    }
//    case GL_INT_VEC3:
//    case GL_BOOL_VEC3: {
//        return Type::null;
//    }
//    case GL_INT_VEC4:
//    case GL_BOOL_VEC4: {
//        return Type::null;
//    }
//    case GL_UNSIGNED_INT: {
//        return Type::GetTypeTemp(GLuint(0));
//    }
//    case GL_UNSIGNED_INT_VEC2:
//    case GL_UNSIGNED_INT_VEC3:
//    case GL_UNSIGNED_INT_VEC4: {
//        return Type::null;
//    }
//    case GL_FLOAT_MAT2:
//    case GL_FLOAT_MAT3:
//    case GL_FLOAT_MAT4:
//    case GL_FLOAT_MAT2x3:
//    case GL_FLOAT_MAT3x2:
//    case GL_FLOAT_MAT2x4:
//    case GL_FLOAT_MAT4x2:
//    case GL_FLOAT_MAT3x4:
//    case GL_FLOAT_MAT4x3: {
//        return Type::null;
//    }
//    default:
//        return Type::null;
//    }
//}
//
//void Material::Bind()
//{
//    if (shader) {
//        shader->Use();
//
//        for (auto& [key, uniform] : uniforms) {
//            SetUniformForShader(shader->GetId(), key, uniform.first, uniform.second);
//        }
//    }
//}
//
//std::shared_ptr<Material> Material::Create()
//{
//    return std::shared_ptr<Material>(new Material);
//}
//
//void Material::LoadFromFile()
//{
//    std::string raw = ResourceManager::AtomicFileRead(GetPath());
//    Json data;
//    
//    try {
//        data = Json::parse(raw);
//    }
//    catch (...) {
//        Logger::LogErrLST("Json parse Material file error");
//        return;
//    }
//
//    if (data.contains("shader")) {
//        shader = FileObject::LoadFileObject<Shader>(data["shader"]);
//
//        last_shader = shader.get();
//
//        if (last_shader)
//        {
//            for (auto& u : last_shader->uniforms) {
//                Type t = CreateTypeForShader(u.type);
//                uniforms[u.name].first = u.type;
//                uniforms[u.name].second = t;
//            }
//        }
//    }
//    if (data.contains("texture")) {
//        texture = FileObject::LoadFileObject<GPUTexture>(data["texture"]);
//    }
//    if (data.contains("shader-params")) {
//        for (auto& [key, value] : data["shader-params"].items()) {
//            if (uniforms.contains(key)) {
//                uniforms[key].second.FromJson(value);
//            }
//        }
//    }
//}
//
//void Material::SaveToFile()
//{
//    Json data;
//    data["shader"] = shader ? shader->GetPath() : "";
//    data["texture"] = texture ? texture->GetPath() : "";
//
//    if (shader) {
//        for (auto& [name, uniform] : uniforms) {
//            data["shader-params"][name] = uniform.second.ToJson();
//        }
//    }
//
//    ResourceManager::AtomicFileWrite(GetPath(), [&](std::ofstream& os) 
//        {
//            os << data;
//        });
//}
//
//
//
//
//
//
//
//void Material::inspectorViewPtr(Type& var, std::string name, size_t id)
//{
//    std::shared_ptr<SharedObject_> obj = var.CastToSharedObject();
//    std::shared_ptr<Material> fileObj = std::dynamic_pointer_cast<Material>(obj);
//    size_t ptr_id = var.GetAddress();
//
//    if (fileObj)
//    {
//        if (fileObj->last_shader != fileObj->shader.get()) 
//        {
//            auto shdr = fileObj->last_shader = fileObj->shader.get();
//
//            if (shdr)
//            {
//                for (auto u : shdr->uniforms) {
//                    Type t = CreateTypeForShader(u.type);
//                    fileObj->uniforms[u.name].first = u.type;
//                    fileObj->uniforms[u.name].second = t;
//                }
//            }
//        }
//    }
//
//
//    if (fileObj)
//    {
//        if (ImGui::Button(std::format("{}##{}", fileObj->GetPath().filename().string(), ptr_id).c_str())) {
//            ImGui::OpenPopup(std::format("Select object [{}]##{}", var.type->pointer_type_name, ptr_id).c_str());
//        }
//
//        ImGui::Indent();
//        for (auto& [name, uniforms] : fileObj->uniforms) {
//            ImGui::DrawTypeVariable(name, uniforms.second, ptr_id);
//        }
//        ImGui::Unindent();
//
//    }
//    else
//    {
//        if (ImGui::Button(std::format("None [{}]##{}", var.type->pointer_type_name, ptr_id).c_str())) {
//            ImGui::OpenPopup(std::format("Select object [{}]##{}", var.type->pointer_type_name, ptr_id).c_str());
//        }
//    }
//
//    if (ImGui::BeginPopupModal(std::format("Select object [{}]##{}", var.type->pointer_type_name, ptr_id).c_str(), NULL, ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoSavedSettings)) {
//
//        ImGui::BeginChild(std::format("ObjectList", ptr_id).c_str(), ImVec2(400, 300), true);
//        if (ImGui::Button(std::format("None", ptr_id).c_str())) {
//            var.ResetShared();
//            ImGui::EndChild();
//            ImGui::CloseCurrentPopup();
//            ImGui::EndPopup();
//            return;
//        }
//
//        // сделать кеш результатов и пересчитывать при обновлении файловой системы
//        ResourceManager::IterateOverAllProjectFiles(".material",
//            [&](fs::path p)
//            {
//                if (ImGui::Button(std::format("{}##{}", p.string(), ptr_id).c_str())) {
//                    var.ResetShared(FileObject::LoadFileObject<Material>(p));
//                    ImGui::CloseCurrentPopup();
//                }
//            }
//        );
//
//        ImGui::EndChild();
//
//        if (ImGui::Button("Close")) {
//            ImGui::CloseCurrentPopup();
//        }
//
//        ImGui::EndPopup();
//    }
//}

#include <Engine/Graphics/Material.hpp>

/*
		название	|  Depth test	|  Depth write	|    Blend			|	DepthFunc  |  Cull
	Opaque			|	on			|		on		|		off			|	 LEQUAL	   |	Back
	AlphaTested		|	on			|		on		|		off			|	 LEQUAL	   |	Back (None)
	Skybox			|	on			|		off		|		off			|	 GEQUAL	   |	Front
	Transparent		|	on			|		off		|		Alpha		|	 LEQUAL	   |	Back (None)
	Additive		|	on			|		off		|		Add			|	 LEQUAL	   |	None
	Volumetric		|	on			|		off		|		Alpha(Add)	|	 LEQUAL	   |	None
*/

Material::_::_()
{
	references[Type::None] =		std::unique_ptr<Material>(new Material(false,false, BlendMode::None,  DepthFunc::LessEqual, CullMode::None));
	references[Type::Opaque] =		std::unique_ptr<Material>(new Material(true, true,  BlendMode::None,  DepthFunc::LessEqual, CullMode::None)); // Front

	references[Type::AlphaTested] = std::unique_ptr<Material>(new Material(true, false,  BlendMode::Alpha,  DepthFunc::LessEqual, CullMode::None));

	references[Type::Skybox] =		std::unique_ptr<Material>(new Material(true, false, BlendMode::None,  DepthFunc::LessEqual, CullMode::Front));

	references[Type::Transparent] = std::unique_ptr<Material>(new Material(true, false, BlendMode::Alpha, DepthFunc::LessEqual, CullMode::None));
	references[Type::Additive] =	std::unique_ptr<Material>(new Material(true, false, BlendMode::Add,   DepthFunc::LessEqual, CullMode::None));
	references[Type::Volumetric] =	std::unique_ptr<Material>(new Material(true, false, BlendMode::Alpha, DepthFunc::LessEqual, CullMode::None));
	references[Type::Draft] =		std::unique_ptr<Material>(new Material(true, false, BlendMode::Alpha, DepthFunc::LessEqual, CullMode::None));
	references[Type::UI] =			std::unique_ptr<Material>(new Material(false,false, BlendMode::Alpha, DepthFunc::LessEqual, CullMode::None));
}
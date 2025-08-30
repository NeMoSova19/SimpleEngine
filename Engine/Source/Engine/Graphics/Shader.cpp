#include <Engine/FileManager/FileManager.hpp>
#include <Engine/Graphics/Shader.hpp>
#include <Engine/Debug/Logger.hpp>
#include <ImGUI/imguiEx.hpp>
#include <GL/glew.h>
#include <GL/wglew.h>
#include <glm/gtc/type_ptr.hpp>
#include <fstream>
#include <iostream>
#include <map>

static std::unordered_map<std::string, GLenum> ShaderTypes
{
    {"VERTEX_SHADER", GL_VERTEX_SHADER},
    {"FRAGMENT_SHADER", GL_FRAGMENT_SHADER},
    {"GEOMETRY_SHADER", GL_GEOMETRY_SHADER},
    {"TESS_CONTROL_SHADER", GL_TESS_CONTROL_SHADER},
    {"TESS_EVALUATION_SHADER", GL_TESS_EVALUATION_SHADER},
    {"COMPUTE_SHADER", GL_COMPUTE_SHADER},
};

void Shader::GetUniforms(GLuint programID)
{
    // 1. Статус линковки
    GLint linkStatus = 0;
    glGetProgramiv(programID, GL_LINK_STATUS, &linkStatus);

    if (linkStatus != GL_TRUE) {
        char infoLog[1024];
        glGetProgramInfoLog(programID, sizeof(infoLog), nullptr, infoLog);
        Logger::LogInfo("Link log: {}", infoLog);
        return;
    }

    // 2. Прикреплённые шейдеры
    //GLint shaderCount = 0;
    //glGetProgramiv(programID, GL_ATTACHED_SHADERS, &shaderCount);
    //Logger::LogInfo("Attached shaders: {}", shaderCount);
    //if (shaderCount > 0) {
    //    std::vector<GLuint> shaders(shaderCount);
    //    glGetAttachedShaders(programID, shaderCount, nullptr, shaders.data());
    //    for (GLuint s : shaders) {
    //        GLint type = 0;
    //        glGetShaderiv(s, GL_SHADER_TYPE, &type);
    //        Logger::LogInfo("  Shader ID {}: type {}", s, type);
    //    }
    //}

    // 3. Активные атрибуты (vertex inputs)
    //GLint attribCount = 0, attribMaxLen = 0;
    //glGetProgramiv(programID, GL_ACTIVE_ATTRIBUTES, &attribCount);
    //glGetProgramiv(programID, GL_ACTIVE_ATTRIBUTE_MAX_LENGTH, &attribMaxLen);
    //Logger::LogInfo("Active attributes: {}", attribCount);
    //if (attribCount > 0) {
    //    std::vector<GLchar> name(attribMaxLen);
    //    for (int i = 0; i < attribCount; ++i) {
    //        GLsizei length = 0;
    //        GLint size = 0;
    //        GLenum type = 0;
    //        glGetActiveAttrib(programID, i, attribMaxLen, &length, &size, &type, name.data());
    //        GLint loc = glGetAttribLocation(programID, name.data());
    //        Logger::LogInfo("  [{}] '{}' type={} size={} loc={}", i, std::string(name.data(), length), type, size, loc);
    //    }
    //}

    // 4. Активные uniform-переменные
    GLint uniCount = 0, uniMaxLen = 0;
    glGetProgramiv(programID, GL_ACTIVE_UNIFORMS, &uniCount);
    glGetProgramiv(programID, GL_ACTIVE_UNIFORM_MAX_LENGTH, &uniMaxLen);
    //Logger::LogInfo("Active uniforms: {}", uniCount);
    uniforms.resize(uniCount);

    if (uniCount > 0) {
        for (int i = 0; i < uniCount; ++i) {
            std::string s(uniMaxLen, '\0');
            char* name = s.data();
            glGetActiveUniform(programID, i, uniMaxLen, &(uniforms[i].length), &(uniforms[i].size), &(uniforms[i].type), name);
            uniforms[i].loc = glGetUniformLocation(programID, name);
            uniforms[i].name = std::string(name);
            //Logger::LogInfo("  [{}] '{}' type={} size={} loc={}", i, uniforms[i].name, uniforms[i].type, uniforms[i].size, uniforms[i].loc);
        }
    }

    
}

Shader::Shader(unsigned int id) : id(id) {}

Shader::~Shader()
{
	glDeleteProgram(id);
}

uint32_t Shader::GetId() const {
    return id;
}

void Shader::Use()
{
	glUseProgram(id);
}

bool Shader::HasUniform(std::string const& name) const
{
    return glGetUniformLocation(id, name.c_str()) >= 0;
}

bool Shader::SetUniform(const std::string& name, float v)
{
    GLint loc = glGetUniformLocation(id, name.c_str());
    if (loc < 0) {
        //Logger::LogErrST("SetUniform<float> '{}' not found", name);
        return false;
    }
    glUniform1f(loc, v);
    return true;
}

bool Shader::SetUniform(const std::string& name, double v)
{
    GLint loc = glGetUniformLocation(id, name.c_str());
    if (loc < 0) {
        //Logger::LogErrST("SetUniform<double> '{}' not found", name);
        return false;
    }
    glUniform1d(loc, v);
    return true;
}

bool Shader::SetUniform(const std::string& name, bool v)
{
    GLint loc = glGetUniformLocation(id, name.c_str());
    if (loc < 0) {
        //Logger::LogInfo("SetUniform<bool> '{}' not found", name);
        return false;
    }
    // В GLSL bool читается через целочисленный униформ
    glUniform1i(loc, v ? 1 : 0);
    return true;
}

bool Shader::SetUniform(const std::string& name, int v)
{
    GLint loc = glGetUniformLocation(id, name.c_str());
    if (loc < 0) {
        //Logger::LogErrST("SetUniform<int> '{}' not found", name);
        return false;
    }
    glUniform1i(loc, v);
    return true;
}

bool Shader::SetUniform(const std::string& name, unsigned int v)
{
    GLint loc = glGetUniformLocation(id, name.c_str());
    if (loc < 0) {
        //Logger::LogErrST("SetUniform<unsigned int> '{}' not found", name);
        return false;
    }
    glUniform1ui(loc, v);
    return true;
}

bool Shader::SetUniform(const std::string& name, const glm::vec2& v)
{
    GLint loc = glGetUniformLocation(id, name.c_str());
    if (loc < 0) {
        //Logger::LogErrST("SetUniform<vec2> '{}' not found", name);
        return false;
    }
    glUniform2f(loc, v.x, v.y);
    return true;
}

bool Shader::SetUniform(const std::string& name, const glm::vec3& v)
{
    GLint loc = glGetUniformLocation(id, name.c_str());
    if (loc < 0) {
        //Logger::LogErrST("SetUniform<vec3> '{}' not found", name);
        return false;
    }
    glUniform3f(loc, v.x, v.y, v.z);
    return true;
}

bool Shader::SetUniform(const std::string& name, const glm::vec4& v)
{
    GLint loc = glGetUniformLocation(id, name.c_str());
    if (loc < 0) {
        //Logger::LogErrST("SetUniform<vec4> '{}' not found", name);
        return false;
    }
    glUniform4f(loc, v.x, v.y, v.z, v.w);
    return true;
}

bool Shader::SetUniform(const std::string& name, const glm::mat4& m)
{
    GLint loc = glGetUniformLocation(id, name.c_str());
    if (loc < 0) {
        //Logger::LogErrST("SetUniform<mat4> '{}' not found", name);
        return false;
    }
    glUniformMatrix4fv(loc, 1, GL_FALSE, glm::value_ptr(m));
    return true;
}

// =======================
// НЕ СДЕЛАНО (заглушки):
//   - массивы uniform (vec[], mat[] и т.п.)
//   - другие размеры матриц (mat2, mat3, dmatX и т.д.)
//   - булевы uniform: glUniform1i для GL_BOOL, GL_BOOL_VEC2/3/4
//   - сэмплеры (uniform sampler*): нужно glUniform1i(location, textureUnit)
//   - uniform-блоки (UBO) и SSBO: binding через glUniformBlockBinding / glShaderStorageBlockBinding
//   - атомарные/ image-переменные


std::shared_ptr<Shader> Shader::Create() {
    return std::make_shared<Shader>(0);
}

std::shared_ptr<Shader> Shader::LoadShaderFromFile(fs::path glslFile) {
    fs::path path = glslFile;
    if (path.extension() != ".glsl") return nullptr;

    auto text = ResourceManager::AtomicFileRead(path);
    std::ifstream file(path);
    std::list<std::pair<std::string, std::string>> shaders_data;
    std::string line;
    while (std::getline(file, line)) {
        auto test = [&]() -> bool
            {
                auto start = line.find('[');
                if (start == std::string::npos) return false;
                auto end = line.find(']', start);
                if (end == std::string::npos) return false;

                std::string type = line.substr(start + 1, end - start - 1);

                if (ShaderTypes.contains(type)) {
                    shaders_data.emplace_back(type, "");
                    return true;
                }
                return false;
            }();

        if (!test && !shaders_data.empty()) {
            shaders_data.back().second += line + '\n';
        }
    }

    std::list<GLuint> shaders;

    int success;
    char infoLog[512];

    GLuint id = glCreateProgram();
    if (!id) {
        Logger::LogErr("Failed to create shader program");
        return nullptr;
    }

    for (auto& [key, data] : shaders_data) {
        const char* ss = data.c_str();

        GLuint shader = glCreateShader(ShaderTypes[key]);
        glShaderSource(shader, 1, &ss, NULL);
        glCompileShader(shader);
        glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
        if (!success) {
            glGetShaderInfoLog(shader, 512, NULL, infoLog);
            Logger::LogErr("{} compilation error: \n{}", key, infoLog);
            continue;
        }

        shaders.push_back(shader);
        glAttachShader(id, shader);
    }

    glLinkProgram(id);

    glGetProgramiv(id, GL_LINK_STATUS, &success);
    if (!success) {
        glGetProgramInfoLog(id, 512, NULL, infoLog);
        Logger::LogErr("Shader Program linking error:\n{}", infoLog);

        for (auto& s : shaders) {
            glDeleteShader(s);
        }
        glDeleteProgram(id);
        id = 0;
        return nullptr;
    }

    for (auto& s : shaders) {
        glDeleteShader(s);
    }

    return std::make_shared<Shader>(id);
}

std::shared_ptr<Shader> Shader::LoadShaderFromFile(fs::path vertexFile, fs::path fragmentFile)
{

    std::string vertexText = ResourceManager::AtomicFileRead(vertexFile);
    std::string fragmentText = ResourceManager::AtomicFileRead(fragmentFile);

    return LoadShaderFromText(vertexText, fragmentText);
}

std::shared_ptr<Shader> Shader::LoadShaderFromText(std::string vertexText, std::string fragmentText)
{
    const char* vss = vertexText.c_str();
    const char* fss = fragmentText.c_str();

    int success;
    char infoLog[512];

    GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vss, NULL);
    glCompileShader(vertexShader);
    glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
        Logger::LogErr("Vertex Shader compilation error: {}", infoLog);
        return nullptr;
    }

    GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fss, NULL);
    glCompileShader(fragmentShader);
    glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(fragmentShader, 512, NULL, infoLog);
        Logger::LogErr("Fragment Shader compilation error: {}", infoLog);

        glDeleteShader(vertexShader);

        return nullptr;
    }

    GLuint shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);

    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
    if (!success) {
        glGetProgramInfoLog(shaderProgram, 512, NULL, infoLog);
        Logger::LogErr("Shader Program linking error: {}", infoLog);

        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);
        //glDeleteProgramsARB(1, &shaderProgram); // ???
        glDeleteProgram(shaderProgram); // Правильный вызов

        return nullptr;
    }

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    return std::make_shared<Shader>(shaderProgram);
}



void Shader::Recompile()
{
    if (id != 0) {
        glDeleteProgram(id);
        id = 0;
    }

    LoadFromFile();
}

void Shader::LoadFromFile() {
    fs::path path = GetPath();
    if (path.extension() != ".glsl") return;

    auto text = ResourceManager::AtomicFileRead(path);
    std::ifstream file(path);
    std::list<std::pair<std::string, std::string>> shaders_data;
    std::string line;
    while (std::getline(file, line)) {
        auto test = [&]() -> bool
            {
                auto start = line.find('[');
                if (start == std::string::npos) return false;
                auto end = line.find(']', start);
                if (end == std::string::npos) return false;

                std::string type = line.substr(start + 1, end - start - 1);

                if (ShaderTypes.contains(type)) {
                    shaders_data.emplace_back(type, "");
                    return true;
                }
                return false;
            }();

        if (!test && !shaders_data.empty()) {
            shaders_data.back().second += line + '\n';
        }
    }

    std::list<GLuint> shaders;

    int success;
    char infoLog[512];

    id = glCreateProgram();
    if (!id) {
        Logger::LogErr("Failed to create shader program");
        return;
    }

    for (auto& [key, data] : shaders_data) {
        const char* ss = data.c_str();

        GLuint shader = glCreateShader(ShaderTypes[key]);
        glShaderSource(shader, 1, &ss, NULL);
        glCompileShader(shader);
        glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
        if (!success) {
            glGetShaderInfoLog(shader, 512, NULL, infoLog);
            Logger::LogErr("{} compilation error: \n{}", key, infoLog);
            continue;
        }

        shaders.push_back(shader);
        glAttachShader(id, shader);
    }

    glLinkProgram(id);

    glGetProgramiv(id, GL_LINK_STATUS, &success);
    if (!success) {
        glGetProgramInfoLog(id, 512, NULL, infoLog);
        Logger::LogErr("Shader Program linking error:\n{}", infoLog);

        for (auto& s : shaders) {
            glDeleteShader(s);
        }
        glDeleteProgram(id);
        id = 0;
        return;
    }

    for (auto& s : shaders) {
        glDeleteShader(s);
    }

    GetUniforms(id);
}

void Shader::SaveToFile() {}

void Shader::inspectorViewPtr(Type& var, std::string name, size_t id)
{
    std::shared_ptr<SharedObject_> obj = var.CastToSharedObject();
    std::shared_ptr<Shader> fileObj = std::dynamic_pointer_cast<Shader>(obj);
    size_t ptr_id = var.GetAddress();

    if (fileObj)
    {
        if (ImGui::Button(std::format("{}##{}", fileObj->GetPath().filename().string(), ptr_id).c_str())) {
            ImGui::OpenPopup(std::format("Select object [{}]##{}", var.type->pointer_type_name, ptr_id).c_str());
        }
        ImGui::SameLine();

        if (ImGui::Button(std::format("Reload##{}", ptr_id).c_str())) {
            fileObj->Recompile();
        }
        
        // 1. Убедимся, что программа активна
        GLint currentProg = 0;
        uint32_t programID = fileObj->id;

        glGetIntegerv(GL_CURRENT_PROGRAM, &currentProg);
        if ((GLuint)currentProg != programID) {
            glUseProgram(programID);
        }



        //for (auto& u : fileObj->uniforms) {
        //    GLenum& type = u.type;
        //    GLint& loc = u.loc;
        //    GLint& i = loc;
        //    std::string& uname = u.name;
        //    GLint size = u.size;

        //    if (type == GL_FLOAT) {
        //        GLfloat v;
        //        glGetUniformfv(programID, loc, &v);
        //        bool edited = false;
        //        edited |= ImGui::LabelTextEx(uname.c_str(), std::to_string(ptr_id).c_str(), &v, 0.001f);
        //        ImGui::SameLine();
        //        edited |= ImGui::InputFieldEx(std::format("{} {}", uname, ptr_id).c_str(), &v);
        //        if(edited) glUniform1f(loc, v);
        //    }

        //    //ImGui::Text(u.name.c_str());

        //    //switch (type) {
        //    //case GL_FLOAT: {
        //    //    GLfloat v;
        //    //    glGetUniformfv(programID, loc, &v);
        //    //    ImGui::LabelTextEx(uname.c_str(), std::to_string(ptr_id).c_str(), &v, 0.001f);
        //    //    ImGui::SameLine();
        //    //    ImGui::InputFieldEx(std::format("{} {}", uname, ptr_id).c_str(), &v);
        //    //    glUniform1f(loc, v);
        //    //    break;
        //    //}
        //    //case GL_FLOAT_VEC2: {
        //    //    GLfloat v[2];
        //    //    glGetUniformfv(programID, loc, v);
        //    //    //Logger::LogInfo(" [{}] '{}' = [{}, {}]", i, uname, v[0], v[1]);
        //    //    break;
        //    //}
        //    //case GL_FLOAT_VEC3: {
        //    //    GLfloat v[3];
        //    //    glGetUniformfv(programID, loc, v);
        //    //    //Logger::LogInfo(" [{}] '{}' = [{}, {}, {}]", i, uname, v[0], v[1], v[2]);
        //    //    break;
        //    //}
        //    //case GL_FLOAT_VEC4: {
        //    //    GLfloat v[4];
        //    //    glGetUniformfv(programID, loc, v);
        //    //    //Logger::LogInfo(" [{}] '{}' = [{}, {}, {}, {}]", i, uname, v[0], v[1], v[2], v[3]);
        //    //    break;
        //    //}
        //    //case GL_INT:
        //    //case GL_BOOL: {
        //    //    GLint v;
        //    //    glGetUniformiv(programID, loc, &v);
        //    //    //Logger::LogInfo(" [{}] '{}' = {}", i, uname, v);
        //    //    break;
        //    //}
        //    //case GL_INT_VEC2:
        //    //case GL_BOOL_VEC2: {
        //    //    GLint v[2];
        //    //    glGetUniformiv(programID, loc, v);
        //    //    //Logger::LogInfo(" [{}] '{}' = [{}, {}]", i, uname, v[0], v[1]);
        //    //    break;
        //    //}
        //    //case GL_INT_VEC3:
        //    //case GL_BOOL_VEC3: {
        //    //    GLint v[3];
        //    //    glGetUniformiv(programID, loc, v);
        //    //    //Logger::LogInfo(" [{}] '{}' = [{}, {}, {}]", i, uname, v[0], v[1], v[2]);
        //    //    break;
        //    //}
        //    //case GL_INT_VEC4:
        //    //case GL_BOOL_VEC4: {
        //    //    GLint v[4];
        //    //    glGetUniformiv(programID, loc, v);
        //    //    //Logger::LogInfo(" [{}] '{}' = [{}, {}, {}, {}]", i, uname, v[0], v[1], v[2], v[3]);
        //    //    break;
        //    //}
        //    //case GL_UNSIGNED_INT:
        //    //case GL_UNSIGNED_INT_VEC2:
        //    //case GL_UNSIGNED_INT_VEC3:
        //    //case GL_UNSIGNED_INT_VEC4: {
        //    //    std::vector<GLuint> v(size);
        //    //    glGetUniformuiv(programID, loc, v.data());
        //    //    //std::string out = "[";
        //    //    //for (int j = 0; j < size; ++j) {
        //    //    //    out += std::to_string(v[j]) + (j + 1 < size ? ", " : "");
        //    //    //}
        //    //    //out += "]";
        //    //    //Logger::LogInfo(" [{}] '{}' = {}", i, uname, out);
        //    //    break;
        //    //}
        //    //case GL_FLOAT_MAT2:
        //    //case GL_FLOAT_MAT3:
        //    //case GL_FLOAT_MAT4:
        //    //case GL_FLOAT_MAT2x3:
        //    //case GL_FLOAT_MAT3x2:
        //    //case GL_FLOAT_MAT2x4:
        //    //case GL_FLOAT_MAT4x2:
        //    //case GL_FLOAT_MAT3x4:
        //    //case GL_FLOAT_MAT4x3: {
        //    //    // считываем size элементов * components
        //    //    int comp = 0;
        //    //    switch (type) {
        //    //    case GL_FLOAT_MAT2: comp = 4; break;
        //    //    case GL_FLOAT_MAT3: comp = 9; break;
        //    //    case GL_FLOAT_MAT4: comp = 16; break;
        //    //    case GL_FLOAT_MAT2x3: comp = 6; break;
        //    //    case GL_FLOAT_MAT3x2: comp = 6; break;
        //    //    case GL_FLOAT_MAT2x4: comp = 8; break;
        //    //    case GL_FLOAT_MAT4x2: comp = 8; break;
        //    //    case GL_FLOAT_MAT3x4: comp = 12; break;
        //    //    case GL_FLOAT_MAT4x3: comp = 12; break;
        //    //    }
        //    //    std::vector<GLfloat> v(comp);
        //    //    glGetUniformfv(programID, loc, v.data());
        //    //    //std::string out = "[";
        //    //    //for (int j = 0; j < comp; ++j) {
        //    //    //    out += std::to_string(v[j]) + (j + 1 < comp ? ", " : "");
        //    //    //}
        //    //    //out += "]";
        //    //    //Logger::LogInfo(" [{}] '{}' = {}", i, uname, out);
        //    //    break;
        //    //}
        //    //default:
        //    //    //Logger::LogInfo(" [{}] '{}' type={} чтение не реализовано", i, uname, type);
        //    //    break;
        //    //}
        //}


        // 4. Восстанавливаем предыдущую программу, если нужно
        if ((GLuint)currentProg != programID) {
            glUseProgram(currentProg);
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
        ResourceManager::IterateOverAllProjectFiles(".glsl",
            [&](fs::path p)
            {
                if (ImGui::Button(std::format("{}##{}", p.string(), ptr_id).c_str())) {
                    var.ResetShared(FileObject::LoadFileObject<Shader>(p));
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

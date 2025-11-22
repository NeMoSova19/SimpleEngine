#include <Engine/Events/MouseModule.hpp>
#include <Engine/Graphics/Texture.hpp>
#include <GL/glew.h>
#define STB_IMAGE_STATIC
#define STB_IMAGE_IMPLEMENTATION
#include <Engine/Graphics/stb_image.hpp>
#include <Engine/Debug/Logger.hpp>




GPUTexture::GPUTexture(unsigned int id, int width, int height) : width(width), height(height) { this->id = id; }

GPUTexture::~GPUTexture()
{
	glDeleteTextures(1, &id);
}

bool GPUTexture::Bind(bool active) const
{
    glBindTexture(GL_TEXTURE_2D, active ? id : 0);
    return true;
}

int GPUTexture::GetWidth() const
{
    return width;
}

int GPUTexture::GetHeight() const
{
    return height;
}

Vector2i GPUTexture::GetSize() const
{
    return {width, height};
}

float GPUTexture::GetAspectRatio() const
{
    return (float)width / height;
}

std::shared_ptr<GPUTexture> GPUTexture::LoadFromCPUTexture(CPUTexture const& image, TextureCreationSettings settings)
{
    int width = image.width;
    int height = image.height;
    unsigned char* data = image.data;

    GLuint texture = 0;
    glCreateTextures(GL_TEXTURE_2D, 1, &texture);

    // Устанавливаем выравнивание пиксельных строк (аналог glPixelStorei)
    glPixelStorei(GL_UNPACK_ALIGNMENT, static_cast<GLint>(settings.unpackAlignment));

    // Выделяем память для всех уровней мип-карты, если они будут нужны
    GLint mipLevels = settings.generateMipmaps ?
        static_cast<GLint>(std::floor(std::log2(std::max(width, height)))) + 1 : 1;

    glTextureStorage2D(texture, mipLevels, settings.internalFormat, width, height);

    // Загружаем пиксели в базовый уровень (0)
    glTextureSubImage2D(
        texture,
        0, 0, 0, width, height,
        GL_RGBA, GL_UNSIGNED_BYTE,
        static_cast<const void*>(data)
    );

    // Устанавливаем параметры фильтрации
    glTextureParameteri(texture, GL_TEXTURE_MIN_FILTER, settings.minFilter);
    glTextureParameteri(texture, GL_TEXTURE_MAG_FILTER, settings.magFilter);

    // Параметры обёртки
    glTextureParameteri(texture, GL_TEXTURE_WRAP_S, settings.wrapS);
    glTextureParameteri(texture, GL_TEXTURE_WRAP_T, settings.wrapT);

    // Если нужны мипмапы
    if (settings.generateMipmaps)
    {
        glTextureParameteri(texture, GL_TEXTURE_BASE_LEVEL, settings.baseLevel);
        glTextureParameteri(texture, GL_TEXTURE_MAX_LEVEL, settings.maxLevel);
        glTextureParameterf(texture, GL_TEXTURE_LOD_BIAS, settings.lodBias);

        glGenerateTextureMipmap(texture);
    }

    // Освобождаем CPU-буфер
    stbi_image_free(data);

    // Возвращаем умный указатель
    return std::shared_ptr<GPUTexture>(new GPUTexture(texture, width, height));
}

std::shared_ptr<GPUTexture> GPUTexture::LoadFromFile(fs::path textureFile, TextureCreationSettings settings)
{
    int width = 0, height = 0, nrChannels = 0;
    unsigned char* data = stbi_load(textureFile.string().c_str(), &width, &height, &nrChannels, 0);

    if (!data)
    {
        Logger::LogErrST("GPUTexture::LoadFromFile -> Не удалось загрузить изображение: {}", textureFile.string());
        return nullptr;
    }

    GLuint texture = 0;
    glCreateTextures(GL_TEXTURE_2D, 1, &texture);

    // Настройка выравнивания пикселей
    glPixelStorei(GL_UNPACK_ALIGNMENT, static_cast<GLint>(settings.unpackAlignment));

    // Определяем формат исходных данных
    GLenum format = (nrChannels == 4) ? GL_RGBA : GL_RGB;
    GLint mipLevels = settings.generateMipmaps
        ? static_cast<GLint>(std::floor(std::log2(std::max(width, height)))) + 1
        : 1;

    // Выделяем память для текстуры (DSA)
    glTextureStorage2D(texture, mipLevels, settings.internalFormat, width, height);

    // Загружаем пиксельные данные напрямую
    glTextureSubImage2D(
        texture,
        0, 0, 0, width, height,
        format, GL_UNSIGNED_BYTE,
        static_cast<const void*>(data)
    );

    // Устанавливаем параметры фильтрации
    glTextureParameteri(texture, GL_TEXTURE_MIN_FILTER, settings.minFilter);
    glTextureParameteri(texture, GL_TEXTURE_MAG_FILTER, settings.magFilter);

    // Параметры обёртки
    glTextureParameteri(texture, GL_TEXTURE_WRAP_S, settings.wrapS);
    glTextureParameteri(texture, GL_TEXTURE_WRAP_T, settings.wrapT);

    // Если включено создание мипов
    if (settings.generateMipmaps)
    {
        glTextureParameteri(texture, GL_TEXTURE_BASE_LEVEL, settings.baseLevel);
        glTextureParameteri(texture, GL_TEXTURE_MAX_LEVEL, settings.maxLevel);
        glTextureParameterf(texture, GL_TEXTURE_LOD_BIAS, settings.lodBias);

        glGenerateTextureMipmap(texture);
    }

    // Освобождаем CPU-буфер
    stbi_image_free(data);

    // Возвращаем готовую текстуру
    return std::shared_ptr<GPUTexture>(new GPUTexture(texture, width, height));
}

std::shared_ptr<GPUTexture> GPUTexture::LoadEmpty()
{
    int width = 1;
    int height = 1;

    // Простая RGBA-текстура 1×1 (белый пиксель)
    unsigned char data[4] = { 255, 255, 255, 255 };

    GLuint texture = 0;
    glCreateTextures(GL_TEXTURE_2D, 1, &texture);

    // Выделяем память для одного уровня мип-карты
    glTextureStorage2D(texture, 1, GL_RGBA8, width, height);

    // Копируем данные в текстуру (без привязки)
    glTextureSubImage2D(
        texture,
        0,              // уровень
        0, 0,           // смещение
        width, height,
        GL_RGBA,        // формат входных данных
        GL_UNSIGNED_BYTE,
        data
    );

    // Настраиваем фильтрацию
    glTextureParameteri(texture, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTextureParameteri(texture, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

    // Обёртка (на всякий случай)
    glTextureParameteri(texture, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTextureParameteri(texture, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    // Возвращаем умный указатель
    return std::shared_ptr<GPUTexture>(new GPUTexture(texture, width, height));
}



void GPUTexture::LoadFromFile()
{
    static auto settings = TextureCreationSettings();

    int nrChannels = 0;
    unsigned char* data = stbi_load(GetPath().string().c_str(), &width, &height, &nrChannels, 0);

    if (!data)
    {
        Logger::LogErrST("GPUTexture::LoadFromFile -> Не удалось загрузить изображение: {}", GetPath().string());
        return;
    }

    // Удаляем старую текстуру, если уже есть
    if (texture != 0)
        glDeleteTextures(1, &texture);

    // Создаём новую текстуру современным способом
    glCreateTextures(GL_TEXTURE_2D, 1, &texture);

    // Настраиваем выравнивание пикселей
    glPixelStorei(GL_UNPACK_ALIGNMENT, static_cast<GLint>(settings.unpackAlignment));

    // Определяем формат входных данных
    GLenum format = (nrChannels == 4) ? GL_RGBA : GL_RGB;

    // Количество уровней мип-карты
    GLint mipLevels = settings.generateMipmaps
        ? static_cast<GLint>(std::floor(std::log2(std::max(width, height)))) + 1
        : 1;

    // Выделяем память под текстуру
    glTextureStorage2D(texture, mipLevels, settings.internalFormat, width, height);

    // Загружаем данные изображения
    glTextureSubImage2D(
        texture,
        0, 0, 0,
        width, height,
        format,
        GL_UNSIGNED_BYTE,
        static_cast<const void*>(data)
    );

    // Настраиваем параметры фильтрации
    glTextureParameteri(texture, GL_TEXTURE_MIN_FILTER, settings.minFilter);
    glTextureParameteri(texture, GL_TEXTURE_MAG_FILTER, settings.magFilter);

    // Настраиваем параметры обёртки
    glTextureParameteri(texture, GL_TEXTURE_WRAP_S, settings.wrapS);
    glTextureParameteri(texture, GL_TEXTURE_WRAP_T, settings.wrapT);

    // Генерируем мипмапы, если нужно
    if (settings.generateMipmaps)
    {
        glTextureParameteri(texture, GL_TEXTURE_BASE_LEVEL, settings.baseLevel);
        glTextureParameteri(texture, GL_TEXTURE_MAX_LEVEL, settings.maxLevel);
        glTextureParameterf(texture, GL_TEXTURE_LOD_BIAS, settings.lodBias);

        glGenerateTextureMipmap(texture);
    }

    // Освобождаем память CPU
    stbi_image_free(data);
}

void GPUTexture::SaveToFile()
{
    //Json data;
    //data["size"] = Type::GetTypeTemp(Vector2(size)).ToJson();
    //os << data;
}

void GPUTexture::inspectorViewPtr(Type& var, std::string name, size_t id)
{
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

    if (ImGui::BeginPopupModal(std::format("Select object [{}]##{}", var.type->pointer_type_name, ptr_id).c_str(), NULL, ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoSavedSettings)) {
        MouseModule::Lock();

        ImGui::BeginChild(std::format("ObjectList", ptr_id).c_str(), ImVec2(400, 300), true);

        if (ImGui::Button(std::format("None", ptr_id).c_str())) {
            var.ResetShared();
            ImGui::EndChild();
            ImGui::CloseCurrentPopup();
            ImGui::EndPopup();
            MouseModule::Unlock();
            return;
        }

        // сделать кеш результатов и пересчитывать при обновлении файловой системы
        ResourceManager::IterateOverAllProjectFiles({ ".png", ".jpg", ".jpeg" },
            [&](fs::path p)
            {
                if (ImGui::Button(std::format("{}##{}", p.string(), ptr_id).c_str())) {
                    var.ResetShared(FileObject::LoadFileObject<GPUTexture>(p));
                    ImGui::CloseCurrentPopup();
                    MouseModule::Unlock();
                }
            }
        );

        ImGui::EndChild();

        if (ImGui::Button("Close")) {
            ImGui::CloseCurrentPopup();
            MouseModule::Unlock();
        }

        if (ImGui::IsKeyPressed(ImGuiKey_Escape)) {
            ImGui::CloseCurrentPopup();
            MouseModule::Unlock();
        }

        // Проверяем клик мышью вне popup
        //if (ImGui::IsMouseDown(0) && !ImGui::IsWindowHovered(ImGuiHoveredFlags_AllowWhenBlockedByPopup))
        //{
        //    ImGui::CloseCurrentPopup();
        //    MouseModule::Unlock();
        //}

        ImGui::EndPopup();
    }
}












CPUTexture::CPUTexture(int width, int height, unsigned char* data) :
    width(width), height(height), data(data)
{
}

CPUTexture::~CPUTexture()
{
    free(data);
}

int CPUTexture::GetWidth() const
{
    return width;
}

int CPUTexture::GetHeight() const
{
    return height;
}

float CPUTexture::GetAspectRatio() const
{
    return (float)width / height;
}

void CPUTexture::SetPixel(int x, int y, RGBA color)
{
    if (x < 0 || x >= width || y < 0 || y >= height)
        return;

    unsigned char r = static_cast<unsigned char>(std::clamp(color.r, 0.0f, 1.0f) * 255);
    unsigned char g = static_cast<unsigned char>(std::clamp(color.g, 0.0f, 1.0f) * 255);
    unsigned char b = static_cast<unsigned char>(std::clamp(color.b, 0.0f, 1.0f) * 255);
    unsigned char a = static_cast<unsigned char>(std::clamp(color.a, 0.0f, 1.0f) * 255);

    const size_t index = (y * width + x) * 4;

    data[index] = r;    
    data[index + 1] = g;
    data[index + 2] = b;
    data[index + 3] = a;
}

RGBA CPUTexture::GetPixel(int x, int y)
{
    if (x < 0 || x >= width || y < 0 || y >= height)
        return RGBA();

    const size_t index = (y * width + x) * 4;

    return RGBA(data[index], data[index + 1], data[index + 2], data[index + 3]);
}

std::shared_ptr<CPUTexture> CPUTexture::LoadFromGPUTexture(GPUTexture const& image)
{
    if (image.id == 0 || image.width == 0 || image.height == 0)
    {
        std::cerr << "ERROR::CPUTexture::LoadFromGPUTexture -> Некорректная текстура!" << std::endl;
        return nullptr;
    }

    const GLsizei w = image.width;
    const GLsizei h = image.height;
    const GLsizei channels = 4;
    const size_t dataSize = static_cast<size_t>(w) * static_cast<size_t>(h) * channels;

    // Выделяем память под данные CPU
    unsigned char* data = (unsigned char*)malloc(dataSize);

    // Используем DSA-функцию glGetTextureImage (без Bind)
    glGetTextureImage(
        image.id,          // ID текстуры
        0,                 // Уровень mipmap
        GL_RGBA,           // Формат пикселей
        GL_UNSIGNED_BYTE,  // Тип данных
        dataSize,          // Размер выделенного буфера
        data               // Указатель, куда сохранить
    );

    // Создаём CPUTexture с передачей владения данными
    return std::shared_ptr<CPUTexture>(new CPUTexture(image.width, image.height, data));
}

std::shared_ptr<CPUTexture> CPUTexture::LoadFromFile(fs::path textureFile)
{
    //stbi_set_flip_vertically_on_load(true);
    int width, height, nrChannels;
    unsigned char* data = stbi_load(textureFile.string().c_str(), &width, &height, &nrChannels, 0);

    return std::shared_ptr<CPUTexture>(new CPUTexture(width, height, data));
}

std::shared_ptr<CPUTexture> CPUTexture::LoadEmpty()
{
    int width{ 1 }, height{ 1 };
    unsigned char* data = (unsigned char*)malloc(1 * 1 * 4);
    if (!data) {
        return nullptr;
    }

    data[0] = data[1] = data[2] = data[3] = 255;

    return std::shared_ptr<CPUTexture>(new CPUTexture(width, height, data));
}

//
//#include <Engine/Events/MouseModule.hpp>
//#include <Engine/Graphics/Texture.hpp>
//#include <GL/glew.h>
//#define STB_IMAGE_STATIC
//#define STB_IMAGE_IMPLEMENTATION
//#include <Engine/Graphics/stb_image.hpp>
//
//
//
//
//GPUTexture::GPUTexture(unsigned int id, int width, int height) : width(width), height(height) { this->id = id; }
//
//GPUTexture::~GPUTexture()
//{
//    glDeleteTextures(1, &id);
//}
//
//bool GPUTexture::Bind(bool active) const
//{
//    glBindTexture(GL_TEXTURE_2D, active ? id : 0);
//    return true;
//}
//
//int GPUTexture::GetWidth() const
//{
//    return width;
//}
//
//int GPUTexture::GetHeight() const
//{
//    return height;
//}
//
//Vector2i GPUTexture::GetSize() const
//{
//    return { width, height };
//}
//
//float GPUTexture::GetAspectRatio() const
//{
//    return (float)width / height;
//}
//
//std::shared_ptr<GPUTexture> GPUTexture::LoadFromCPUTexture(CPUTexture const& image, TextureCreationSettings settings)
//{
//    int width = image.width, height = image.height;
//    unsigned char* data = image.data;
//
//    unsigned int texture;
//    glGenTextures(1, &texture);
//    glBindTexture(GL_TEXTURE_2D, texture);
//
//    glPixelStorei(GL_UNPACK_ALIGNMENT, (GLint)settings.unpackAlignment);
//
//    glTexImage2D(GL_TEXTURE_2D, 0,
//        settings.internalFormat,
//        width, height,
//        0,
//        GL_RGBA,
//        GL_UNSIGNED_BYTE,
//        (GLvoid*)data);
//
//
//    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, settings.minFilter);
//    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, settings.magFilter);
//
//    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, settings.wrapS);
//    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, settings.wrapT);
//
//    if (settings.generateMipmaps)
//    {
//        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_BASE_LEVEL, settings.baseLevel);
//        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, settings.maxLevel);
//        glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_LOD_BIAS, settings.lodBias);
//
//        glGenerateMipmap(GL_TEXTURE_2D);
//    }
//
//    glBindTexture(GL_TEXTURE_2D, 0);
//
//    stbi_image_free(data);
//
//    return std::shared_ptr<GPUTexture>(new GPUTexture(texture, width, height));
//}
//
//std::shared_ptr<GPUTexture> GPUTexture::LoadFromFile(fs::path textureFile, TextureCreationSettings settings)
//{
//    //stbi_set_flip_vertically_on_load(true);
//    int width, height, nrChannels;
//    unsigned char* data = stbi_load(textureFile.string().c_str(), &width, &height, &nrChannels, 0);
//
//    unsigned int texture;
//    glGenTextures(1, &texture);
//    glBindTexture(GL_TEXTURE_2D, texture);
//
//    glPixelStorei(GL_UNPACK_ALIGNMENT, (GLint)settings.unpackAlignment);
//
//    glTexImage2D(GL_TEXTURE_2D, 0,
//        settings.internalFormat,
//        width, height,
//        0,
//        nrChannels == 4 ? GL_RGBA : GL_RGB,
//        GL_UNSIGNED_BYTE,
//        (GLvoid*)data);
//
//
//    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, settings.minFilter);
//    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, settings.magFilter);
//
//    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, settings.wrapS);
//    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, settings.wrapT);
//
//    if (settings.generateMipmaps)
//    {
//        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_BASE_LEVEL, settings.baseLevel);
//        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, settings.maxLevel);
//        glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_LOD_BIAS, settings.lodBias);
//
//        glGenerateMipmap(GL_TEXTURE_2D);
//    }
//
//    glBindTexture(GL_TEXTURE_2D, 0);
//
//    stbi_image_free(data);
//
//    return std::shared_ptr<GPUTexture>(new GPUTexture(texture, width, height));
//}
//
//std::shared_ptr<GPUTexture> GPUTexture::LoadEmpty()
//{
//    int width{ 1 }, height{ 1 };
//    unsigned char* data = (unsigned char*)malloc(1 * 1 * 4);
//
//    if (!data) {
//        return nullptr;
//    }
//
//    data[0] = data[1] = data[2] = data[3] = 255;
//
//    unsigned int texture;
//    glGenTextures(1, &texture);
//    glBindTexture(GL_TEXTURE_2D, texture);
//    glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
//    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0,
//        GL_RGBA, GL_UNSIGNED_BYTE, (GLvoid*)data);
//    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
//    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
//    glBindTexture(GL_TEXTURE_2D, 0);
//
//    free(data);
//
//    return std::shared_ptr<GPUTexture>(new GPUTexture(texture, width, height));
//}
//
//
//
//void GPUTexture::LoadFromFile()
//{
//    static auto settings = TextureCreationSettings();
//    int nrChannels;
//    unsigned char* data = stbi_load(GetPath().string().c_str(), &width, &height, &nrChannels, 0);
//
//    glGenTextures(1, &texture);
//    glBindTexture(GL_TEXTURE_2D, texture);
//
//    glPixelStorei(GL_UNPACK_ALIGNMENT, (GLint)settings.unpackAlignment);
//
//    glTexImage2D(GL_TEXTURE_2D, 0,
//        settings.internalFormat,
//        width, height,
//        0,
//        nrChannels == 4 ? GL_RGBA : GL_RGB,
//        GL_UNSIGNED_BYTE,
//        (GLvoid*)data);
//
//
//    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, settings.minFilter);
//    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, settings.magFilter);
//
//    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, settings.wrapS);
//    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, settings.wrapT);
//
//    if (settings.generateMipmaps)
//    {
//        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_BASE_LEVEL, settings.baseLevel);
//        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, settings.maxLevel);
//        glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_LOD_BIAS, settings.lodBias);
//
//        glGenerateMipmap(GL_TEXTURE_2D);
//    }
//
//    glBindTexture(GL_TEXTURE_2D, 0);
//
//    stbi_image_free(data);
//}
//
//void GPUTexture::SaveToFile()
//{
//    //Json data;
//    //data["size"] = Type::GetTypeTemp(Vector2(size)).ToJson();
//    //os << data;
//}
//
//void GPUTexture::inspectorViewPtr(Type& var, std::string name, size_t id)
//{
//    std::shared_ptr<SharedObject_> obj = var.CastToSharedObject();
//    std::shared_ptr<FileObject> fileObj = std::dynamic_pointer_cast<FileObject>(obj);
//    size_t ptr_id = var.GetAddress();
//
//    if (fileObj)
//    {
//        if (ImGui::Button(std::format("{}##{}", fileObj->GetPath().filename().string(), ptr_id).c_str())) {
//            ImGui::OpenPopup(std::format("Select object [{}]##{}", var.type->pointer_type_name, ptr_id).c_str());
//        }
//    }
//    else
//    {
//        if (ImGui::Button(std::format("None [{}]##{}", var.type->pointer_type_name, ptr_id).c_str())) {
//            ImGui::OpenPopup(std::format("Select object [{}]##{}", var.type->pointer_type_name, ptr_id).c_str());
//        }
//    }
//
//    if (ImGui::BeginPopupModal(std::format("Select object [{}]##{}", var.type->pointer_type_name, ptr_id).c_str(), NULL, ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoSavedSettings)) {
//        MouseModule::Lock();
//
//        ImGui::BeginChild(std::format("ObjectList", ptr_id).c_str(), ImVec2(400, 300), true);
//
//        if (ImGui::Button(std::format("None", ptr_id).c_str())) {
//            var.ResetShared();
//            ImGui::EndChild();
//            ImGui::CloseCurrentPopup();
//            ImGui::EndPopup();
//            MouseModule::Unlock();
//            return;
//        }
//
//        // сделать кеш результатов и пересчитывать при обновлении файловой системы
//        ResourceManager::IterateOverAllProjectFiles({ ".png", ".jpg", ".jpeg" },
//            [&](fs::path p)
//            {
//                if (ImGui::Button(std::format("{}##{}", p.string(), ptr_id).c_str())) {
//                    var.ResetShared(FileObject::LoadFileObject<GPUTexture>(p));
//                    ImGui::CloseCurrentPopup();
//                    MouseModule::Unlock();
//                }
//            }
//        );
//
//        ImGui::EndChild();
//
//        if (ImGui::Button("Close")) {
//            ImGui::CloseCurrentPopup();
//            MouseModule::Unlock();
//        }
//
//        if (ImGui::IsKeyPressed(ImGuiKey_Escape)) {
//            ImGui::CloseCurrentPopup();
//            MouseModule::Unlock();
//        }
//
//        // Проверяем клик мышью вне popup
//        if (ImGui::IsMouseDown(0) && !ImGui::IsWindowHovered(ImGuiHoveredFlags_AllowWhenBlockedByPopup))
//        {
//            ImGui::CloseCurrentPopup();
//            MouseModule::Unlock();
//        }
//
//        ImGui::EndPopup();
//    }
//}
//
//
//
//
//
//
//
//
//
//
//
//
//CPUTexture::CPUTexture(int width, int height, unsigned char* data) :
//    width(width), height(height), data(data)
//{
//}
//
//CPUTexture::~CPUTexture()
//{
//    free(data);
//}
//
//int CPUTexture::GetWidth() const
//{
//    return width;
//}
//
//int CPUTexture::GetHeight() const
//{
//    return height;
//}
//
//float CPUTexture::GetAspectRatio() const
//{
//    return (float)width / height;
//}
//
//void CPUTexture::SetPixel(int x, int y, RGBA color)
//{
//    if (x < 0 || x >= width || y < 0 || y >= height)
//        return;
//
//    unsigned char r = static_cast<unsigned char>(std::clamp(color.r, 0.0f, 1.0f) * 255);
//    unsigned char g = static_cast<unsigned char>(std::clamp(color.g, 0.0f, 1.0f) * 255);
//    unsigned char b = static_cast<unsigned char>(std::clamp(color.b, 0.0f, 1.0f) * 255);
//    unsigned char a = static_cast<unsigned char>(std::clamp(color.a, 0.0f, 1.0f) * 255);
//
//    const size_t index = (y * width + x) * 4;
//
//    data[index] = r;
//    data[index + 1] = g;
//    data[index + 2] = b;
//    data[index + 3] = a;
//}
//
//RGBA CPUTexture::GetPixel(int x, int y)
//{
//    if (x < 0 || x >= width || y < 0 || y >= height)
//        return RGBA();
//
//    const size_t index = (y * width + x) * 4;
//
//    return RGBA(data[index], data[index + 1], data[index + 2], data[index + 3]);
//}
//
//std::shared_ptr<CPUTexture> CPUTexture::LoadFromGPUTexture(GPUTexture const& image)
//{
//    unsigned char* data = (unsigned char*)malloc(image.width * image.height * 4);
//
//    glBindTexture(GL_TEXTURE_2D, image.id);
//
//    glGetTexImage(
//        GL_TEXTURE_2D,     // Цель
//        0,                 // Уровень mipmap
//        GL_RGBA,           // Формат
//        GL_UNSIGNED_BYTE,  // Тип данных
//        data             // Куда сохранить
//    );
//
//    glBindTexture(GL_TEXTURE_2D, 0);
//
//    return std::shared_ptr<CPUTexture>(new CPUTexture(image.width, image.height, data));
//}
//
//std::shared_ptr<CPUTexture> CPUTexture::LoadFromFile(fs::path textureFile)
//{
//    //stbi_set_flip_vertically_on_load(true);
//    int width, height, nrChannels;
//    unsigned char* data = stbi_load(textureFile.string().c_str(), &width, &height, &nrChannels, 0);
//
//    return std::shared_ptr<CPUTexture>(new CPUTexture(width, height, data));
//}
//
//std::shared_ptr<CPUTexture> CPUTexture::LoadEmpty()
//{
//    int width{ 1 }, height{ 1 };
//    unsigned char* data = (unsigned char*)malloc(1 * 1 * 4);
//    if (!data) {
//        return nullptr;
//    }
//
//    data[0] = data[1] = data[2] = data[3] = 255;
//
//    return std::shared_ptr<CPUTexture>(new CPUTexture(width, height, data));
//}

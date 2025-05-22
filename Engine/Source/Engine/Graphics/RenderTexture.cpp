#include <Engine/Graphics/RenderTexture.hpp>
#include <iostream>

RenderTexture::RenderTexture()
{
    // Создание FBO
    glGenFramebuffers(1, &fbo);
    glBindFramebuffer(GL_FRAMEBUFFER, fbo);

    // Создание текстуры
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);

    // Установка параметров фильтрации и обёртки
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    // Привязка текстуры к FBO в качестве цветового аттачмента
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, texture, 0);

    // Создание Renderbuffer для глубины и стэнсила
    glGenRenderbuffers(1, &rbo);
    glBindRenderbuffer(GL_RENDERBUFFER, rbo);
    // Выделение памяти для renderbuffer
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, rbo);

    // Отвязываем FBO
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}


RenderTexture::RenderTexture(Vector2i size) :
    size(size)
{
    // Создание FBO
    glGenFramebuffers(1, &fbo);
    glBindFramebuffer(GL_FRAMEBUFFER, fbo);

    // Создание текстуры
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);
    // Выделение памяти для текстуры
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, size.x, size.y, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);

    // Установка параметров фильтрации и обёртки
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    // Привязка текстуры к FBO в качестве цветового аттачмента
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, texture, 0);

    // Создание Renderbuffer для глубины и стэнсила
    glGenRenderbuffers(1, &rbo);
    glBindRenderbuffer(GL_RENDERBUFFER, rbo);
    // Выделение памяти для renderbuffer
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, size.x, size.y);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, rbo);

    // Проверка корректности FBO
    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
        std::cerr << "ERROR::RENDERTEXTURE:: Framebuffer не корректен!" << std::endl;

    // Отвязываем FBO
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

std::shared_ptr<RenderTexture> RenderTexture::Create()
{
    return std::shared_ptr<RenderTexture>(new RenderTexture);
}

std::shared_ptr<RenderTexture> RenderTexture::Create(Vector2i size)
{
    return std::shared_ptr<RenderTexture>(new RenderTexture(size));
}

RenderTexture::~RenderTexture() {
    glDeleteFramebuffers(1, &fbo);
    glDeleteTextures(1, &texture);
    glDeleteRenderbuffers(1, &rbo);
}


void RenderTexture::AllocateStorage() {
    // Обновляем хранилище для текстуры
    glBindTexture(GL_TEXTURE_2D, texture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, size.x, size.y, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);

    // Обновляем хранилище для renderbuffer
    glBindRenderbuffer(GL_RENDERBUFFER, rbo);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, size.x, size.y);
}

void RenderTexture::LoadFromFile()
{
    std::string text = ResourceManager::AtomicFileRead(GetPath());
    Json data;
    data = Json::parse(text);

    if (data.empty()) return;
 
    if (data.contains("size"))
    {
        Vector2 size;
        Type t = Type::GetType(size);
        t.FromJson(data["size"]);
        Resize(size);
    }
}

void RenderTexture::SaveToFile(std::ofstream& os)
{
    Json data;
    data["size"] = Type::GetTypeTemp(Vector2(size)).ToJson();
    os << data;
}

constexpr Vector2i RenderTexture::GetSize() const
{
    return size;
}

bool RenderTexture::Bind(bool active) const
{
    glBindTexture(GL_TEXTURE_2D, active ? texture : 0);
    return true;
}

bool RenderTexture::BindAsRenderTarget(bool active)
{
    glBindFramebuffer(GL_FRAMEBUFFER, active ? fbo : 0);
    glViewport(size.x * viewport.GetLeft(), size.y * viewport.GetTop(), size.x * viewport.GetWidth(), size.y * viewport.GetHeight());
    return true;
}

void RenderTexture::Resize(Vector2i newSize) {
    // Если размеры не изменились, ничего не делаем
    if (size.x == newSize.x && size.y == newSize.y)
        return;

    size = newSize;
    AllocateStorage();
}
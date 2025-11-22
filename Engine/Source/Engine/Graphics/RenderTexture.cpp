#include <Engine/Graphics/RenderTexture.hpp>
#include <iostream>

RenderTexture::RenderTexture(Vector2i size) :
    size(size)
{
    // Создание FBO
    glCreateFramebuffers(1, &fbo);
    //glBindFramebuffer(GL_FRAMEBUFFER, fbo);

    // Создание текстуры
    glCreateTextures(GL_TEXTURE_2D, 1, &texture);

    // Выделение памяти для текстуры
    glTextureStorage2D(texture, 1, GL_RGBA8, size.x, size.y);

    // Установка параметров фильтрации и обёртки
    glTextureParameteri(texture, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTextureParameteri(texture, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTextureParameteri(texture, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTextureParameteri(texture, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    // Привязка текстуры к FBO в качестве цветового аттачмента
    glNamedFramebufferTexture(fbo, GL_COLOR_ATTACHMENT0, texture, 0);

    // Создание Renderbuffer для глубины и стэнсила
    glCreateRenderbuffers(1, &rbo);
    
    // Выделение памяти для renderbuffer
    glNamedRenderbufferStorage(rbo, GL_DEPTH24_STENCIL8, size.x, size.y);

    // Привязка рендербуфера к фреймбуферу
    glNamedFramebufferRenderbuffer(fbo, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, rbo);

    // Проверка корректности FBO
    auto res = glCheckNamedFramebufferStatus(fbo, GL_FRAMEBUFFER);
    if (res != GL_FRAMEBUFFER_COMPLETE)
        std::cerr << "ERROR::RENDERTEXTURE:: Framebuffer не корректен!" << std::endl;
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

float RenderTexture::GetAspectRatio() const
{
    return float(size.x) / size.y;
}

void RenderTexture::AllocateStorage() {
    // Освобождаем старые ресурсы, если они уже существуют
    if (texture)
        glDeleteTextures(1, &texture);
    if (rbo)
        glDeleteRenderbuffers(1, &rbo);

    // Создаём новые объекты
    glCreateTextures(GL_TEXTURE_2D, 1, &texture);
    glCreateRenderbuffers(1, &rbo);

    // Выделяем память для текстуры (immutable storage)
    glTextureStorage2D(texture, 1, GL_RGBA8, size.x, size.y);

    // Настройки фильтрации и обёртки
    glTextureParameteri(texture, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTextureParameteri(texture, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTextureParameteri(texture, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTextureParameteri(texture, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    // Выделяем память под глубину/стенсил
    glNamedRenderbufferStorage(rbo, GL_DEPTH24_STENCIL8, size.x, size.y);

    // Привязываем всё к фреймбуферу (если он уже создан)
    if (fbo) {
        glNamedFramebufferTexture(fbo, GL_COLOR_ATTACHMENT0, texture, 0);
        glNamedFramebufferRenderbuffer(fbo, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, rbo);
    }

    // Проверка FBO
    if (fbo) {
        auto status = glCheckNamedFramebufferStatus(fbo, GL_FRAMEBUFFER);
        if (status != GL_FRAMEBUFFER_COMPLETE)
            std::cerr << "RenderTexture::AllocateStorage — Framebuffer incomplete: " << status << std::endl;
    }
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

void RenderTexture::SaveToFile()
{
    Json data;
    data["size"] = Type::GetTypeTemp(Vector2(size)).ToJson();
    ResourceManager::AtomicFileWrite(GetPath(), [&](std::ofstream& os)
        {
            os << data;
        });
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
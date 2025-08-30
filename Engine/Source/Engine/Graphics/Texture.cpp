#include <Engine/Graphics/Texture.hpp>
#include <GL/glew.h>
#define STB_IMAGE_STATIC
#define STB_IMAGE_IMPLEMENTATION
#include <Engine/Graphics/stb_image.hpp>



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
    int width = image.width, height = image.height;
    unsigned char* data = image.data;

    unsigned int texture;
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);

    glPixelStorei(GL_UNPACK_ALIGNMENT, (GLint)settings.unpackAlignment);

    glTexImage2D(GL_TEXTURE_2D, 0,
        settings.internalFormat,
        width, height,
        0,
        GL_RGBA,
        GL_UNSIGNED_BYTE,
        (GLvoid*)data);


    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, settings.minFilter);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, settings.magFilter);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, settings.wrapS);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, settings.wrapT);

    if (settings.generateMipmaps)
    {
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_BASE_LEVEL, settings.baseLevel);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, settings.maxLevel);
        glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_LOD_BIAS, settings.lodBias);

        glGenerateMipmap(GL_TEXTURE_2D);
    }

    glBindTexture(GL_TEXTURE_2D, 0);

    stbi_image_free(data);

    return std::shared_ptr<GPUTexture>(new GPUTexture(texture, width, height));
}

std::shared_ptr<GPUTexture> GPUTexture::LoadFromFile(fs::path textureFile, TextureCreationSettings settings)
{
    //stbi_set_flip_vertically_on_load(true);
    int width, height, nrChannels;
    unsigned char* data = stbi_load(textureFile.string().c_str(), &width, &height, &nrChannels, 0);

    unsigned int texture;
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);

    glPixelStorei(GL_UNPACK_ALIGNMENT, (GLint)settings.unpackAlignment);

    glTexImage2D(GL_TEXTURE_2D, 0,
        settings.internalFormat,
        width, height,
        0,
        nrChannels == 4 ? GL_RGBA : GL_RGB,
        GL_UNSIGNED_BYTE,
        (GLvoid*)data);


    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, settings.minFilter);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, settings.magFilter);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, settings.wrapS);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, settings.wrapT);

    if (settings.generateMipmaps)
    {
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_BASE_LEVEL, settings.baseLevel);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, settings.maxLevel);
        glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_LOD_BIAS, settings.lodBias);

        glGenerateMipmap(GL_TEXTURE_2D);
    }

    glBindTexture(GL_TEXTURE_2D, 0);

    stbi_image_free(data);

    return std::shared_ptr<GPUTexture>(new GPUTexture(texture, width, height));
}

std::shared_ptr<GPUTexture> GPUTexture::LoadEmpty()
{
    int width{ 1 }, height{ 1 };
    unsigned char* data = (unsigned char*)malloc(1 * 1 * 4);

    if (!data) {
        return nullptr;
    }

    data[0] = data[1] = data[2] = data[3] = 255;

    unsigned int texture;
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0,
        GL_RGBA, GL_UNSIGNED_BYTE, (GLvoid*)data);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glBindTexture(GL_TEXTURE_2D, 0);

    free(data);

    return std::shared_ptr<GPUTexture>(new GPUTexture(texture, width, height));
}



void GPUTexture::LoadFromFile()
{
    static auto settings = TextureCreationSettings();
    int nrChannels;
    unsigned char* data = stbi_load(GetPath().string().c_str(), &width, &height, &nrChannels, 0);

    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);

    glPixelStorei(GL_UNPACK_ALIGNMENT, (GLint)settings.unpackAlignment);

    glTexImage2D(GL_TEXTURE_2D, 0,
        settings.internalFormat,
        width, height,
        0,
        nrChannels == 4 ? GL_RGBA : GL_RGB,
        GL_UNSIGNED_BYTE,
        (GLvoid*)data);


    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, settings.minFilter);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, settings.magFilter);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, settings.wrapS);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, settings.wrapT);

    if (settings.generateMipmaps)
    {
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_BASE_LEVEL, settings.baseLevel);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, settings.maxLevel);
        glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_LOD_BIAS, settings.lodBias);

        glGenerateMipmap(GL_TEXTURE_2D);
    }

    glBindTexture(GL_TEXTURE_2D, 0);

    stbi_image_free(data);
}

void GPUTexture::SaveToFile()
{
    //Json data;
    //data["size"] = Type::GetTypeTemp(Vector2(size)).ToJson();
    //os << data;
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
    unsigned char* data = (unsigned char*)malloc(image.width * image.height * 4);

    glBindTexture(GL_TEXTURE_2D, image.id);

    glGetTexImage(
        GL_TEXTURE_2D,     // Цель
        0,                 // Уровень mipmap
        GL_RGBA,           // Формат
        GL_UNSIGNED_BYTE,  // Тип данных
        data             // Куда сохранить
    );

    glBindTexture(GL_TEXTURE_2D, 0);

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

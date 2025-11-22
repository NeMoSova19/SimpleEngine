#pragma once
#include <Engine/Graphics/RenderSource.hpp>
#include <Engine/Core/Vector2.hpp>
#include <Engine/Core/Color.hpp>
#include <filesystem>
#include <GL/glew.h>
#include <memory>


namespace fs = std::filesystem;

struct TextureCreationSettings {

	// Форматы
	GLenum internalFormat = GL_RGBA8;

	// Фильтрация
	GLenum minFilter = GL_NEAREST;
	GLenum magFilter = GL_NEAREST;

	// Поведение по краям
	GLenum wrapS = GL_CLAMP_TO_EDGE;
	GLenum wrapT = GL_CLAMP_TO_EDGE;

	// MIPMAP
	bool generateMipmaps = false;             // Генерировать ли mipmap
	int baseLevel = 0;                        // Базовый уровень LOD
	int maxLevel = 1000;                      // Максимальный уровень LOD
	float lodBias = 0.0f;                     // Смещение уровня детализации

	// Выравнивание
	enum class UnpackAlignment : GLint
	{
		P1b = 1,
		P2b = 2,
		P3b = 3,
		P4b = 4,
	} unpackAlignment;
};

class CPUTexture;

class ENGINE_API GPUTexture : public RenderSource, public FileObject
{
public:
	friend CPUTexture;

	GPUTexture(GPUTexture const&) = delete;
	~GPUTexture();

	bool Bind(bool active = true) const override;

	int GetWidth() const;
	int GetHeight() const;
	Vector2i GetSize() const override;

	float GetAspectRatio() const;

	static std::shared_ptr<GPUTexture> LoadFromCPUTexture(CPUTexture const& image, TextureCreationSettings settings = TextureCreationSettings());
	static std::shared_ptr<GPUTexture> LoadFromFile(fs::path textureFile, TextureCreationSettings settings = TextureCreationSettings());
	static std::shared_ptr<GPUTexture> Create() { return LoadEmpty(); }
	static std::shared_ptr<GPUTexture> LoadEmpty();

private:
	GPUTexture(unsigned int id, int width, int height);
	//unsigned int id;
	int width, height;

protected:

	void LoadFromFile() override;
	void SaveToFile() override;

	static void inspectorViewPtr(Type& var, std::string name, size_t id);

	CLASSREGISTER1(GPUTexture)
		type->inspectorViewPtr = inspectorViewPtr;
	CLASSREGISTER2
};

class ENGINE_API CPUTexture
{
public:
	friend GPUTexture;

	CPUTexture(CPUTexture const&) = delete;
	~CPUTexture();

	int GetWidth() const;
	int GetHeight() const;
	
	float GetAspectRatio() const;

	void SetPixel(int x, int y, RGBA color);
	RGBA GetPixel(int x, int y);

	static std::shared_ptr<CPUTexture> LoadFromGPUTexture(GPUTexture const& image);
	static std::shared_ptr<CPUTexture> LoadFromFile(fs::path textureFile);
	static std::shared_ptr<CPUTexture> LoadEmpty();

private:
	CPUTexture(int width, int height, unsigned char* data);
	int width, height;
	unsigned char* data;
};


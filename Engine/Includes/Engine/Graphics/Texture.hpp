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
	GLenum format = GL_RGBA;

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

class GPUTexture : public RenderSource, public FileObject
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
	void SaveToFile(std::ofstream&) override;


	CLASSREGISTER1(GPUTexture)
		//DEFINEMETHOD(SourceImage, SetPath)
		//DEFINEVAR(SourceImage, topLeft)
		//DEFINEVAR(SourceImage, bottomRight)
		//DEFINEVARSETTER(SourceImage, pathToImage, SetPath)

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
			ResourceManager::IterateOverAllProjectFiles({ ".png", ".jpg", ".jpeg" },
				[&](fs::path p)
				{
					if (ImGui::Button(std::format("{}##{}", p.string(), ptr_id).c_str())) {
						var.ResetShared(FileObject::LoadFileObject<GPUTexture>(p));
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

		//type->inspectorView = [](Type& val, std::string name, size_t id) {
		//SourceImage value = val._getter ?
		//	val._getter->Apply().Get<SourceImage>() :
		//	val.Get<SourceImage>();
		//
		//bool edited{ false };
		//
		//if (ImGui::Button(value.pathToImage.empty() ? "None" : value.pathToImage.filename().string().c_str())) {
		//	ImGui::OpenPopup("Select asset");
		//}
		//
		//if (ImGui::BeginDragDropTarget()) {
		//	if (const ImGuiPayload* payload = ImGui::AcceptDragDropPayload("FILE_PATH")) {
		//		auto payloadObject = *(fs::path*)(payload->Data);
		//		value.SetPath(payloadObject);
		//	}
		//	ImGui::EndDragDropTarget();
		//}
		//
		//if (ImGui::BeginPopupModal("Select asset", NULL, ImGuiWindowFlags_AlwaysAutoResize)) {
		//	[&]()
		//		{
		//			std::string searchBuffer;
		//			ImGui::InputText("Search", &searchBuffer);
		//
		//			ImGui::BeginChild("AssetList", ImVec2(400, 300), true);
		//			if (ImGui::Button("None")) {
		//				value.Reset();
		//				ImGui::EndChild();
		//				ImGui::CloseCurrentPopup();
		//				ImGui::EndPopup();
		//				edited = true;
		//				return;
		//			}
		//			for (auto& u : fs::recursive_directory_iterator(fs::current_path())) {
		//				if (ImageValidExtension(u.path().extension().string())) {
		//					if (searchBuffer.empty() || FindIgnoreCase(u.path().filename().string(), searchBuffer)) {
		//						if (ImGui::Button(u.path().filename().string().c_str())) {
		//							value.SetPath(u.path());
		//							ImGui::EndChild();
		//							ImGui::CloseCurrentPopup();
		//							ImGui::EndPopup();
		//							edited = true;
		//							return;
		//						}
		//					}
		//				}
		//			}
		//
		//			ImGui::EndChild();
		//
		//			if (ImGui::Button("Close")) {
		//				ImGui::CloseCurrentPopup();
		//			}
		//
		//			ImGui::EndPopup();
		//		}();
		//}
		//
		//if (edited) {
		//	if (val._setter) {
		//		val._setter->Apply({ Type::GetType(value) });
		//	}
		//	else {
		//		val.Get<SourceImage>() = value;
		//	}
		//}
		//
		//};
	CLASSREGISTER2(GPUTexture)
};

class CPUTexture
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


#pragma once
#include <Engine/Core/Color.hpp>
#include <Engine/Core/Component.hpp>
#include <Engine/Events/IEventOnEditable.hpp>
#include <Engine/Graphics/Texture.hpp>
#include <Engine/Graphics/Material.hpp>
#include <Engine/Settings.hpp>



//struct SourceImage
//{
//	fs::path pathToImage{};
//	std::shared_ptr<GPUTexture> texture;
//
//	Vector2 topLeft, bottomRight;
//
//	void SetPath(fs::path path) {
//		pathToImage = path;
//		texture = GPUTexture::LoadFromFile(path);
//	}
//
//	void Reset() {
//		pathToImage.clear();
//		texture.reset();
//	}
//
//	static bool ImageValidExtension(std::string ext) {
//		return (ext == ".png") || (ext == ".jpg") || (ext == ".bmp");
//	}
//
//	static bool FindIgnoreCase(std::string where, std::string what) {
//		std::transform(where.begin(), where.end(), where.begin(), [](unsigned char c) { return std::tolower(c); });
//		std::transform(what.begin(), what.end(), what.begin(), [](unsigned char c) { return std::tolower(c); });
//		return where.find(what) != std::string::npos;
//	}
//
//	CLASSREGISTER1(SourceImage)
//		DEFINEMETHOD(SourceImage, SetPath)
//		DEFINEVAR(SourceImage, topLeft)
//		DEFINEVAR(SourceImage, bottomRight)
//		DEFINEVARSETTER(SourceImage, pathToImage, SetPath)
//
//		type->inspectorView = [](Type& val, std::string name, size_t id) {
//		SourceImage value = val._getter ?
//			val._getter->Apply().Get<SourceImage>() :
//			val.Get<SourceImage>();
//
//		bool edited{ false };
//
//		if (ImGui::Button(value.pathToImage.empty() ? "None" : value.pathToImage.filename().string().c_str())) {
//			ImGui::OpenPopup("Select asset");
//		}
//		
//		if (ImGui::BeginDragDropTarget()) {
//			if (const ImGuiPayload* payload = ImGui::AcceptDragDropPayload("FILE_PATH")) {
//				auto payloadObject = *(fs::path*)(payload->Data);
//				value.SetPath(payloadObject);
//			}
//			ImGui::EndDragDropTarget();
//		}
//		
//		if (ImGui::BeginPopupModal("Select asset", NULL, ImGuiWindowFlags_AlwaysAutoResize)) {
//			[&]()
//				{
//					std::string searchBuffer;
//					ImGui::InputText("Search", &searchBuffer);
//
//					ImGui::BeginChild("AssetList", ImVec2(400, 300), true);
//					if (ImGui::Button("None")) {
//						value.Reset();
//						ImGui::EndChild();
//						ImGui::CloseCurrentPopup();
//						ImGui::EndPopup();
//						edited = true;
//						return;
//					}
//					for (auto& u : fs::recursive_directory_iterator(fs::current_path())) {
//						if (ImageValidExtension(u.path().extension().string())) {
//							if (searchBuffer.empty() || FindIgnoreCase(u.path().filename().string(), searchBuffer)) {
//								if (ImGui::Button(u.path().filename().string().c_str())) {
//									value.SetPath(u.path());
//									ImGui::EndChild();
//									ImGui::CloseCurrentPopup();
//									ImGui::EndPopup();
//									edited = true;
//									return;
//								}
//							}
//						}
//					}
//
//					ImGui::EndChild();
//
//					if (ImGui::Button("Close")) {
//						ImGui::CloseCurrentPopup();
//					}
//
//					ImGui::EndPopup();
//				}();
//		}
//		
//		if (edited) {
//			if (val._setter) {
//				val._setter->Apply({ Type::GetType(value) });
//			}
//			else {
//				val.Get<SourceImage>() = value;
//			}
//		}
//
//		};
//	CLASSREGISTER2(SourceImage)
//};

struct Image : public virtual GraphicComponent
{
	// Events
	void OnDraw(std::shared_ptr<Vertex2DArray>&, RenderStates&) override;

	// Setters
	void SetColor(RGBA color);

	// Getters
	RGBA GetColor();
	Vector2 GetImageSize();

	RGBA col;
	std::shared_ptr<Shader> shader;
	std::shared_ptr<GPUTexture> texture;
	std::shared_ptr<Material> material;
private:
	//SourceImage sourceImage;

	CLASSREGISTER1(Image)
		PATHFORCOMPONENT("2D/")
	ADDBASES(Image, GraphicComponent)
	DEFINEVAR(Image, col)
	DEFINEVAR(Image, texture)
	DEFINEVAR(Image, shader)
	DEFINEVAR(Image, material)
	//DEFINEVAR(Image, sourceImage)
	CLASSREGISTER2(Image)
};

struct Sprite : public virtual GraphicComponent, public ITransformEditableHandler
{
	// Events
	void OnEditable(EditData state) override;
	void OnDraw(std::shared_ptr<Vertex2DArray>&, RenderStates&) override;

	// Setters
	void SetColor(RGBA color);
	void SetImage(std::string path);
	void SetRowCount(size_t cnt);
	void SetColumnCount(size_t cnt);
	void SetNumber(size_t num);
	void SetRow(size_t cnt);
	void SetColumn(size_t cnt);
	void NextNumber();
	void SetAnimationTime(float sec);

	// Getters
	RGBA GetColor();
	std::string GetImage();
	size_t GetRowCount();
	size_t GetColumnCount();
	size_t GetNumber();
	size_t GetRow();
	size_t GetColumn();
	float  GetAnimationTime();



private:
	size_t column_count{ 1 }, row_count{ 1 }, number{ 0 };
	float anim_time{ 0 }, total_anim_time{ 0 };

	RGBA col;
	std::string image_path{};
	
	void upd();

	CLASSREGISTER1(Sprite)
		PATHFORCOMPONENT("2D/")
	ADDBASES(Sprite, GraphicComponent)
	DEFINEVAR(Sprite, col)
	DEFINEVAR(Sprite, image_path)
	DEFINEVAR(Sprite, anim_time)
	DEFINEVAR(Sprite, total_anim_time)
	DEFINEVAR(Sprite, column_count)
	DEFINEVAR(Sprite, row_count)
	DEFINEVAR(Sprite, number)
	CLASSREGISTER2(Sprite)
};


#pragma once
#include <Engine/Core/Component.hpp>
#include <Engine/Events/IEventOnEditable.hpp>

class RawModel : public FileObject
{
public:
	RawModel(RawModel const&) = delete;
	~RawModel() = default;

	static std::shared_ptr<RawModel> Create() { return std::shared_ptr<RawModel>(new RawModel); }

protected:
	RawModel() = default;

	void LoadFromFile() override {}
	void SaveToFile() override {}


	CLASSREGISTER1(RawModel)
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
			ResourceManager::IterateOverAllProjectFiles(".obj",
				[&](fs::path p)
				{
					if (ImGui::Button(std::format("{}##{}", p.string(), ptr_id).c_str())) {
						var.ResetShared(FileObject::LoadFileObject<RawModel>(p));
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
	CLASSREGISTER2
};

struct Mesh : public virtual GraphicComponent, public ITransformEditableHandler
{
	void Awake() override;

	void OnEditable(EditData) override;

	void OnDraw3D(std::shared_ptr<Vertex3DArray>&, RenderStates&) override;

	std::shared_ptr<Shader> shader;
	std::shared_ptr<RawModel> model;
	std::shared_ptr<GPUTexture> texture;
	std::shared_ptr<GPUTexture> normalMap;
	std::shared_ptr<GPUTexture> roughnessMap;
	std::shared_ptr<GPUTexture> metallicMap;
	std::shared_ptr<GPUTexture> aoMap;

private:
	void* model_ptr{ nullptr };

	void Load();
	//fs::path pathToMesh{"Assets\\Meshes\\Monkey.obj"};
	//fs::path pathToMesh{"Assets\\Meshes\\Test.obj"};
	//fs::path pathToMesh{"Assets\\Meshes\\Utena.obj"};
	bool needUpdate{ false };

	CLASSREGISTER1(Mesh)
	PATHFORCOMPONENT("3D/")
	DEFINEVAR(shader)
	DEFINEVAR(model)
	DEFINEVAR(texture)
	DEFINEVAR(normalMap)
	DEFINEVAR(roughnessMap)
	DEFINEVAR(metallicMap)
	DEFINEVAR(aoMap)
	CLASSREGISTER2
};
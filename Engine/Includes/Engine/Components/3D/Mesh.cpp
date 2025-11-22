#include <ParallelTaskScheduler/TaskScheduler.hpp>
#include <Engine/Components/3D/Mesh.hpp>
#include <Engine/Events/MouseModule.hpp>
#include <Engine/Core/GameObject.hpp>
#include <Engine/Core/ITransform.hpp>
#include <Engine/Graphics/Shader.hpp>
#include <fstream>
#include <sstream>

void RawModel::inspectorViewPtr(Type& var, std::string name, size_t id)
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
		ResourceManager::IterateOverAllProjectFiles(".obj",
			[&](fs::path p)
			{
				if (ImGui::Button(std::format("{}##{}", p.string(), ptr_id).c_str())) {
					var.ResetShared(FileObject::LoadFileObject<RawModel>(p));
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
		//	ImGui::CloseCurrentPopup();
		//	MouseModule::Unlock();
		//}

		ImGui::EndPopup();
	}
}

void Mesh::Awake() 
{
	if(model.get()) Load();
}

void Mesh::OnEditable(EditData)
{
	rs.worldPosition = GetGameObject()->transform->GetGlobalPosition3D();
}

void Mesh::OnDrawAdvanced(std::shared_ptr<VertexAdvanced>& va_, RenderStates& rs)
{
	rs.rotation = GetGameObject()->transform->GetRotation3D();

	rs.shader = shader;
	rs.texture = texture;
	rs.normal = normalMap;
	rs.roughness = roughnessMap;
	rs.metallic = metallicMap;
	rs.ao = aoMap;

	if (model.get() != model_ptr) {
		if (model.get())
		{
			Load();
		}
		else
		{
			model_ptr = model.get();
			va_->Clear();
		}
	}
}

struct MinusOne {
	int64_t data{ -1 };
};

void Mesh::Load()
{
	vaa->Reset();
	vaa->SetPrimitiveType(PrimitiveType::Triangles);

	rs.worldPosition = GetGameObject()->transform->GetGlobalPosition3D();
	model_ptr = model.get();

	auto vf_pos = std::make_shared<VertexBuffer<Vector3>>(VertexFormat::Position);
	//auto vf_col = std::make_shared<VertexBuffer<RGBA>>(VertexFormat::Color);
	auto vf_uv = std::make_shared<VertexBuffer<Vector2>>(VertexFormat::UV);

	vaa->Add(std::dynamic_pointer_cast<IVertexBuffer>(vf_pos));
	//vaa->Add(std::dynamic_pointer_cast<IVertexBuffer>(vf_col));
	vaa->Add(std::dynamic_pointer_cast<IVertexBuffer>(vf_uv));


	TaskScheduler::AddTask(
		[&](WorkerThread&)
		{
			std::vector<uint32_t> indexes;

			std::vector<Vector3> vertexes_help;
			std::vector<Vector2> uv_help;

			std::vector<Vector3> vertexes;
			std::vector<Vector2> uv;

			//std::vector<RGBA> color;

			std::unordered_map<size_t, MinusOne> numerating;
			int64_t current_index{ 0 };
			bool with_ui{ false };

			std::ifstream in(model->GetPath());

			if (!in.is_open()) return false;
			std::string line;

			while (!in.eof()) {
				std::getline(in, line);

				if (line.empty()) continue;

				std::stringstream ss(line);
				std::string id; ss >> id;

				if (id == "v") { // vertex
					Vector3 v3d;
					ss >> v3d.x >> v3d.y >> v3d.z;
					vertexes_help.emplace_back(std::move(v3d));
					continue;
				}

				if (id == "vt") { // uv
					with_ui |= 1;
					Vector2 v2d;
					ss >> v2d.x >> v2d.y;
					uv_help.emplace_back(std::move(v2d));
					continue;
				}

				if (id == "f" && !with_ui) { // face: v

					for (int i = 0; i < 3; i++) {
						size_t _id; ss >> _id;
						auto& r_id = numerating[_id].data;

						if (r_id == -1) {
							r_id = current_index++;
							vertexes.emplace_back(vertexes_help[_id - 1]);
						}

						indexes.emplace_back(r_id);
					}

					continue;
				}

				if (id == "f" && with_ui) { // face: v/vt
					std::string v_id_s, vt_id_s;
					size_t v_id, vt_id;

					for (auto _ = 0; _ < 3; _++)
					{
						std::getline(ss, v_id_s, '/');
						std::getline(ss, vt_id_s, ' ');

						v_id = std::stoull(v_id_s);
						vt_id = std::stoull(vt_id_s);

						size_t _id = v_id * uv_help.size() + vt_id;
						auto& r_id = numerating[_id].data;

						if (r_id == -1) {
							r_id = current_index++;
							vertexes.emplace_back(vertexes_help[v_id - 1]);
							uv.emplace_back(uv_help[vt_id - 1]);
						}

						indexes.emplace_back(r_id);
					}

					continue;
				}
			}
			in.close();


			std::dynamic_pointer_cast<VertexBuffer<Vector3>>(vaa->Get(VertexFormat::Position))->Swap(vertexes);
			//std::dynamic_pointer_cast<VertexBuffer<RGBA>>(vaa->Get(VertexFormat::Color))->Swap(color);
			std::dynamic_pointer_cast<VertexBuffer<Vector2>>(vaa->Get(VertexFormat::UV))->Swap(uv);
			vaa->SetIndices(indexes);
			return true;
		}
	);
}

CLASSREGISTER1CPP(Mesh)
PATHFORCOMPONENT("3D/")
DEFINEVAR(shader)
DEFINEVAR(model)
DEFINEVAR(texture)
DEFINEVAR(normalMap)
DEFINEVAR(roughnessMap)
DEFINEVAR(metallicMap)
DEFINEVAR(aoMap)
CLASSREGISTER2CPP


/*
TaskScheduler::AddTask(
		[&](WorkerThread&)
		{
			std::vector<uint32_t> indexes;
			std::vector<Vertex3D> vertexes;
			std::ifstream in(model->GetPath());

			if (!in.is_open()) return false;
			std::string line;

			while (!in.eof()) {
				std::getline(in, line);

				if (line.empty()) continue;

				std::stringstream ss(line);
				char id; ss >> id;

				if (id == 'v') { // vertex
					Vertex3D v3d;
					ss >> v3d.position.x >> v3d.position.y >> v3d.position.z;
					//ss >> v3d.r >> v3d.g >> v3d.b;
					//v3d.r = v3d.g = v3d.b = 0.77f;
					vertexes.emplace_back(std::move(v3d));
					//va3->Append(v3d);
					continue;
				}

				if (id == 'f') { // face
					uint32_t a, b, c;// , d{ 0 };
					ss >> a >> b >> c;// >> d;
					//if (!d) { // triangle
					indexes.emplace_back(a - 1);
					indexes.emplace_back(b - 1);
					indexes.emplace_back(c - 1);
					//}
					//else { // quad
					//	indexes.emplace_back(a - 1);
					//	indexes.emplace_back(b - 1);
					//	indexes.emplace_back(c - 1);
					//
					//	indexes.emplace_back(c - 1);
					//	indexes.emplace_back(d - 1);
					//	indexes.emplace_back(a - 1);
					//}
					continue;
				}
			}
			in.close();

			va3d->SetVertexes(vertexes);
			va3d->SetIndices(std::move(indexes));
			needUpdate = true;
			return true;
		}
*/




//void MeshAdvanced::Awake()
//{
//	if (model.get()) Load();
//}
//
//void MeshAdvanced::OnEditable(EditData)
//{
//	rs.worldPosition = GetGameObject()->transform->GetGlobalPosition3D();
//}
//
//void MeshAdvanced::OnDrawAdvanced(std::shared_ptr<VertexAdvanced>& va_, RenderStates& rs)
//{
//	rs.rotation = GetGameObject()->transform->GetRotation3D();
//
//	rs.shader = shader;
//	rs.texture = texture;
//	rs.normal = normalMap;
//	rs.roughness = roughnessMap;
//	rs.metallic = metallicMap;
//	rs.ao = aoMap;
//
//	if (model.get() != model_ptr) {
//		if (model.get())
//		{
//			Load();
//		}
//		else
//		{
//			model_ptr = model.get();
//			va_->Clear();
//		}
//	}
//}
//
//
//void MeshAdvanced::Load()
//{
//	vaa->Reset();
//	vaa->SetPrimitiveType(PrimitiveType::Triangles);
//
//	rs.worldPosition = GetGameObject()->transform->GetGlobalPosition3D();
//	model_ptr = model.get();
//
//	auto vf_pos = std::make_shared<VertexBuffer<Vector3>>(VertexFormat::Position);
//	//auto vf_col = std::make_shared<VertexBuffer<RGBA>>(VertexFormat::Color);
//	auto vf_uv = std::make_shared<VertexBuffer<Vector2>>(VertexFormat::UV);
//
//	vaa->Add(std::dynamic_pointer_cast<IVertexBuffer>(vf_pos));
//	//vaa->Add(std::dynamic_pointer_cast<IVertexBuffer>(vf_col));
//	vaa->Add(std::dynamic_pointer_cast<IVertexBuffer>(vf_uv));
//	
//
//	TaskScheduler::AddTask(
//		[&](WorkerThread&)
//		{
//			std::vector<uint32_t> indexes;
//
//			std::vector<Vector3> vertexes_help;
//			std::vector<Vector2> uv_help;
//			
//			std::vector<Vector3> vertexes;
//			std::vector<Vector2> uv;
//			
//			//std::vector<RGBA> color;
//			
//			std::unordered_map<size_t, MinusOne> numerating;
//			int64_t current_index{ 0 };
//			bool with_ui{ false };
//
//			std::ifstream in(model->GetPath());
//
//			if (!in.is_open()) return false;
//			std::string line;
//
//			while (!in.eof()) {
//				std::getline(in, line);
//
//				if (line.empty()) continue;
//
//				std::stringstream ss(line);
//				std::string id; ss >> id;
//
//				if (id == "v") { // vertex
//					Vector3 v3d;
//					ss >> v3d.x >> v3d.y >> v3d.z;
//					vertexes_help.emplace_back(std::move(v3d));
//					continue;
//				}
//
//				if (id == "vt") { // uv
//					with_ui |= 1;
//					Vector2 v2d;
//					ss >> v2d.x >> v2d.y;
//					uv_help.emplace_back(std::move(v2d));
//					continue;
//				}
//
//				if (id == "f" && !with_ui) { // face: v
//
//					for (int i = 0; i < 3; i++) {
//						size_t _id; ss >> _id;
//						auto& r_id = numerating[_id].data;
//
//						if (r_id == -1) {
//							r_id = current_index++;
//							vertexes.emplace_back(vertexes_help[_id - 1]);
//						}
//
//						indexes.emplace_back(r_id);
//					}
//
//					continue;
//				}
//
//				if (id == "f" && with_ui) { // face: v/vt
//					std::string v_id_s, vt_id_s;
//					size_t v_id, vt_id;
//
//					for (auto _ = 0; _ < 3; _++) 
//					{
//						std::getline(ss, v_id_s, '/');
//						std::getline(ss, vt_id_s, ' ');
//
//						v_id = std::stoull(v_id_s);
//						vt_id = std::stoull(vt_id_s);
//
//						size_t _id = v_id * uv_help.size() + vt_id;
//						auto& r_id = numerating[_id].data;
//
//						if (r_id == -1) {
//							r_id = current_index++;
//							vertexes.emplace_back(vertexes_help[v_id - 1]);
//							uv.emplace_back(uv_help[vt_id - 1]);
//						}
//
//						indexes.emplace_back(r_id);
//					}
//
//					continue;
//				}
//			}
//			in.close();
//
//
//			std::dynamic_pointer_cast<VertexBuffer<Vector3>>(vaa->Get(VertexFormat::Position))->Swap(vertexes);
//			//std::dynamic_pointer_cast<VertexBuffer<RGBA>>(vaa->Get(VertexFormat::Color))->Swap(color);
//			std::dynamic_pointer_cast<VertexBuffer<Vector2>>(vaa->Get(VertexFormat::UV))->Swap(uv);
//			vaa->SetIndices(indexes); 
//			return true;
//		}
//	);
//}
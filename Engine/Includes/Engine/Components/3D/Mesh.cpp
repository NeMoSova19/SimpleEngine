#include <Engine/Components/3D/Mesh.hpp>
#include <Engine/Core/GameObject.hpp>
#include <Engine/Core/ITransform.hpp>
#include <fstream>
#include <sstream>
#include <ParallelTaskScheduler/TaskScheduler.hpp>

void Mesh::Awake() 
{
	if(model.get()) Load();
}

void Mesh::OnEditable(EditData)
{
	rs.worldPosition = GetGameObject()->transform->GetGlobalPosition3D();
}

void Mesh::OnDraw3D(std::shared_ptr<Vertex3DArray>& va, RenderStates& rs)
{
	rs.rotation = GetGameObject()->transform->GetRotation3D();

	rs.shader = shader;
	rs.texture = texture;
	rs.normal = normalMap;
	rs.roughness = roughnessMap;
	rs.metallic = metallicMap;
	rs.ao = aoMap;

	if (needUpdate) {
		needUpdate = false;
		va3d->Update();
		va3d->UpdateIndices();
	}
	if (model.get() != model_ptr) {
		if (model.get()) 
		{
			Load();
		}
		else 
		{
			model_ptr = model.get();
			va3d->Clear();
			va3d->Update();
			va3d->UpdateIndices();
		}
	}
}

struct MinusOne {
	int64_t data{ -1 };
};

void Mesh::Load()
{
	va3d->Clear();
	va3d->SetPrimitiveType(PrimitiveType::Triangles);
	rs.worldPosition = GetGameObject()->transform->GetGlobalPosition3D();
	model_ptr = model.get();

	TaskScheduler::AddTask(
		[&](WorkerThread&)
		{
			std::vector<Vertex3D> vertex3D;

			std::vector<uint32_t> indexes;
			std::vector<Vector3> vertexes;
			std::vector<Vector2> uv;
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
					vertexes.emplace_back(std::move(v3d));
					continue;
				}

				if (id == "vt") { // uv
					with_ui |= 1;
					Vector2 v2d;
					ss >> v2d.x >> v2d.y;
					uv.emplace_back(std::move(v2d));
					continue;
				}

				if (id == "f" && !with_ui) { // face: v
					//uint32_t a, b, c;
					//ss >> a >> b >> c;

					for (int i = 0; i < 3; i++) {
						size_t _id; ss >> _id;
						auto& r_id = numerating[_id].data;

						if (r_id == -1) {
							r_id = current_index++;
							Vertex3D v;
							v.position = vertexes[_id - 1];
							vertex3D.emplace_back(std::move(v));
						}

						indexes.emplace_back(r_id);
					}
					
					//indexes.emplace_back(a - 1);
					//indexes.emplace_back(b - 1);
					//indexes.emplace_back(c - 1);
					continue;
				}

				if (id == "f" && with_ui) { // face: v/vt
					std::string v_id_s, vt_id_s;
					size_t v_id, vt_id;
					
					{ // 1 / 3
						std::getline(ss, v_id_s, '/');
						std::getline(ss, vt_id_s, ' ');

						v_id = std::stoull(v_id_s);
						vt_id = std::stoull(vt_id_s);

						size_t _id = v_id * uv.size() + vt_id;
						auto& r_id = numerating[_id].data;

						if (r_id == -1) {
							r_id = current_index++;
							Vertex3D v;
							v.position = vertexes[v_id - 1];
							v.uv = uv[vt_id - 1];
							vertex3D.emplace_back(std::move(v));
						}

						indexes.emplace_back(r_id);
					}

					{ // 2 / 3
						std::getline(ss, v_id_s, '/');
						std::getline(ss, vt_id_s, ' ');

						v_id = std::stoull(v_id_s);
						vt_id = std::stoull(vt_id_s);

						size_t _id = v_id * uv.size() + vt_id;
						auto& r_id = numerating[_id].data;

						if (r_id == -1) {
							r_id = current_index++;
							Vertex3D v;
							v.position = vertexes[v_id - 1];
							v.uv = uv[vt_id - 1];
							vertex3D.emplace_back(std::move(v));
						}

						indexes.emplace_back(r_id);
					}

					{ // 3 / 3
						std::getline(ss, v_id_s, '/');
						std::getline(ss, vt_id_s);

						v_id = std::stoull(v_id_s);
						vt_id = std::stoull(vt_id_s);

						size_t _id = v_id * uv.size() + vt_id;
						auto& r_id = numerating[_id].data;

						if (r_id == -1) {
							r_id = current_index++;
							Vertex3D v;
							v.position = vertexes[v_id - 1];
							v.uv = uv[vt_id - 1];
							vertex3D.emplace_back(std::move(v));
						}

						indexes.emplace_back(r_id);
					}
					
					continue;
				}
			}
			in.close();

			va3d->SetVertexes(vertex3D);
			va3d->SetIndices(std::move(indexes));
			needUpdate = true;
			return true;
		}
	);
}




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
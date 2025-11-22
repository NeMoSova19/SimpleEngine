#include <Engine/Core/ITransform.hpp>
#include <Engine/Window/SubWindow.hpp>
#include <Engine/Core/GameObject.hpp>
//#include <Engine/Components/Camera/Camera.hpp>
//#include <Engine/Graphics/RenderStates.hpp>
//#include <Engine/Events/MouseModule.hpp>
//#include <Engine/Graphics/Texture.hpp>
//#include <Engine/Graphics/Shader.hpp>
//#include <glm/gtc/type_ptr.hpp>

void SubWindow::Awake() {
	//renderTexture = FileObject::LoadFileObject<RenderTexture>("Assets/RenderTextures/SubWindowRT.rtex");
	//renderTexture->Resize({ 720,480 });
}
void SubWindow::OnDrawAdvanced(std::shared_ptr<VertexAdvanced>&, RenderStates& rs)
{
	vaa->SetPrimitiveType(PrimitiveType::TriangleFan);
	auto vb_pos = VertexBuffer<Vector2>::Create(VertexFormat::Position2D, 4);
	auto vb_col = VertexBuffer<RGBA>::Create(VertexFormat::Color, 4);
	auto vb_uv = VertexBuffer<Vector2>::Create(VertexFormat::UV, 4);
	vaa->Add(vb_pos);
	vaa->Add(vb_col);
	vaa->Add(vb_uv);

	auto& transform = GetGameObject()->transform;
	auto posByPivot = transform->GetPosition(ITransform::Type::Global);
	auto size_2 = transform->GetSize() / 2.f;
	
	vb_pos->Set(0, posByPivot - size_2);
	vb_pos->Set(1, posByPivot + Vector2(size_2.x, -size_2.y));
	vb_pos->Set(2, posByPivot + size_2);
	vb_pos->Set(3, posByPivot + Vector2(-size_2.x, size_2.y));

	vb_col->Resize(4, RGBA::White);

	rs.texture = std::dynamic_pointer_cast<RenderSource>(renderTexture);

	vb_uv->Set(0, { 0,0 });
	vb_uv->Set(1, { 1,0 });
	vb_uv->Set(2, { 1,1 });
	vb_uv->Set(3, { 0,1 });
}
void SubWindow::OnDraft(Draft&) {

}
void SubWindow::OnDestroy() {

}

//void SubWindow::OnDraw(std::shared_ptr<Vertex2DArray> & v2da, RenderStates& rs) {
//	v2da = va;
//	rs.texture = this;
//}
//void SubWindow::OnDraft(Draft&) {
//
//}
//void SubWindow::OnDestroy() {
//	allOpenedSubWindows.erase(it);
//}
//
//SubWindow::SubWindow()
//	: RenderTexture(size)
//{
//	va[0].color = RGBA::White;
//	va[1].color = RGBA::White;
//	va[2].color = RGBA::White;
//	va[3].color = RGBA::White;
//
//	va[0].uv = {0, 1};
//	va[1].uv = {1, 1};
//	va[2].uv = {1, 0};
//	va[3].uv = {0, 0};
//
//	va[0].position = { (float)pos.x, (float)pos.y };
//	va[1].position = { (float)pos.x + size.x, (float)pos.y };
//	va[2].position = { (float)pos.x + size.x, (float)pos.y + size.y };
//	va[3].position = { (float)pos.x, (float)pos.y + size.y };
//	
//	va.Update();
//
//	allOpenedSubWindows.push_front(this);
//	it = allOpenedSubWindows.begin();
//
//	subWindow_sub += MouseModule::onMousePress.Add(this, &SubWindow::OnMousePress);
//}
//
//bool SubWindow::Draw(std::shared_ptr<Window> renderTarget) const
//{
//	Vector2 rt_size = renderTarget->GetSize();
//	view.SetHeight(rt_size.y);
//	view.SetAspectRatio(rt_size.x / rt_size.y);
//	view.SetPosition(rt_size / 2);
//
//	renderTarget->BindAsRenderTarget();
//	RenderStates::Default.shader->Use();
//	RenderStates::Default.shader->UniformMatrix("model", glm::mat4(1));
//	RenderStates::Default.shader->UniformMatrix("projview", view.GetProjectionMatrix() * view.GetViewMatrix());
//	this->Bind();
//
//	va.Draw();
//
//	renderTarget->BindAsRenderTarget(false);
//
//	return true;
//}
//
//void SubWindow::Resize(Vector2i newSize)
//{
//	RenderTexture::Resize(newSize);
//	va[0].position = { (float)pos.x, (float)pos.y };
//	va[1].position = { (float)pos.x + size.x, (float)pos.y };
//	va[2].position = { (float)pos.x + size.x, (float)pos.y + size.y };
//	va[3].position = { (float)pos.x, (float)pos.y + size.y };
//	
//	va.Update();
//}
//
//void SubWindow::SetPosition(Vector2i const& p)
//{
//	pos = p;
//	va[0].position = { (float)pos.x, (float)pos.y };
//	va[1].position = { (float)pos.x + size.x, (float)pos.y };
//	va[2].position = { (float)pos.x + size.x, (float)pos.y + size.y };
//	va[3].position = { (float)pos.x, (float)pos.y + size.y };
//	
//	va.Update();
//}
//
//Vector2i SubWindow::GetPosition() const
//{
//	return pos;
//}
//
//bool SubWindow::ContainsPoint(Vector2 point) const
//{
//	const Vector2 rel = point - Vector2(pos);
//	return rel.AllMoreEqThan(0) && rel.AllLessEqThan(size);
//}
//
//std::shared_ptr<Camera> SubWindow::GetCamera()
//{
//	return Camera::GetCameraOnRenderTarget(dynamic_cast<RenderTarget*>(this));
//}
//
//
//
//std::weak_ptr<GameObject> ABCDE(std::weak_ptr<GameObject> obj, std::list<std::weak_ptr<GameObject>> const& objects) {
//	if (obj.expired() || !obj.expired() && !obj.lock()) {
//		return objects.back();
//	}
//	if (objects.size() == 1) return objects.front();
//	for (auto it = objects.rbegin(); it != objects.rend(); it++)
//	{
//		if (it->expired()) continue;
//
//		if (it->lock() == obj.lock()) {
//			auto it_next = it;
//			it_next++;
//			if (it_next != objects.rend()) return *it_next;
//		}
//	}
//	return objects.back();
//}
//
//
//
//#include <Editor/Components/Hierarchy.hpp>
//#include <Editor/Components/OverViewPortGUI.hpp>
//
//
//
//void SubWindow::OnMousePress(MouseData)
//{
//	if (!OverViewPortGUI::physicsActive || OverViewPortGUI::pause) {
//		if (ContainsPoint(MouseModule::GetMouseWindowPos())) {
//			auto objects = MouseModule::CastPointer();
//			if (!objects.empty()) {
//				Hierarchy::selectedObject = ABCDE(Hierarchy::selectedObject, objects);
//			}
//			else {
//				Hierarchy::selectedObject.reset();
//			}
//		}
//	}
//}

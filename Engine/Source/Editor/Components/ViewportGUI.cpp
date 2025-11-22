#include <Editor/Components/Hierarchy.hpp>
#include <Editor/Components/OverViewPortGUI.hpp>
#include <Editor/Components/ViewportGUI.hpp>
#include <Engine/Debug/Logger.hpp>
#include <Engine/Events/MouseModule.hpp>
#include <Engine/Graphics/RenderSource.hpp>
#include <Engine/Serialization/Object.hpp>
#include <Engine/Window/Window.hpp>
#include <ImGUI/ImGUI.hpp>


void ViewportGUI::Awake()
{
	ind = allOpenedViewports.size();
	allOpenedViewports.push_front(this);
	it = allOpenedViewports.begin();
}

//std::shared_ptr<GameObject> ABCDE(std::shared_ptr<GameObject> obj, std::vector<std::shared_ptr<GameObject>> const& objects) {
//	if (!obj) {
//		return objects.back();
//	}
//	if (objects.size() == 1) return objects.front();
//	for(auto it = objects.rbegin(); it != objects.rend(); it++)
//	{
//		if (*it == obj) {
//			auto it_next = it;
//			it_next++;
//			if (it_next != objects.rend()) return *it_next;
//		}
//	}
//	return objects.back();
//}

std::weak_ptr<GameObject> ABCDE(std::weak_ptr<GameObject> obj, std::list<std::weak_ptr<GameObject>> const& objects) {
	if (obj.expired() || !obj.expired() && !obj.lock()) {
		return objects.back();
	}
	if (objects.size() == 1) return objects.front();
	for (auto it = objects.rbegin(); it != objects.rend(); it++)
	{
		if (it->expired()) continue;
		auto lock = it->lock();

		if (lock == obj.lock()) {
			auto it_next = it;
			it_next++;
			if (it_next != objects.rend()) return *it_next;
		}
	}
	return objects.back();
}


void ViewportGUI::OnGUI()
{
	if (ImGui::Begin(std::format("GameWindow##{}", ind).c_str(), nullptr, ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse))
	{

		if (!renderTarget) { ImGui::End(); return; }
		std::shared_ptr<RenderTexture> ptr = std::dynamic_pointer_cast<RenderTexture>(renderTarget);
		if (!ptr) { ImGui::End(); return; }


		// Получаем размер содержимого окна
		ImVec2 winSize_im = ImGui::GetContentRegionAvail();;


		// Получаем точку начала текстуры
		ImVec2 topLeft_im = ImGui::GetCursorScreenPos();
		imagePos = { topLeft_im.x, topLeft_im.y };


		// Изменение размера текстуры
		Vector2i target_size = renderTarget->GetSize();
		if (target_size.x != winSize_im.x || target_size.y != winSize_im.y) {
			ptr->Resize({ (int)winSize_im.x, (int)winSize_im.y });
			ptr->SaveFileObject();
		}

		// Рисуем текстуру во всё доступное пространство
		ImGui::Image(renderTarget->GetHandle(), winSize_im, ImVec2(0, 1), ImVec2(1, 0));
	}
	ImGui::End();

}

void ViewportGUI::OnDestroy()
{
	allOpenedViewports.erase(it);
}


bool ViewportGUI::ContainsPoint(Vector2 point) const 
{
	if (!renderTarget) return false;
	point -= imagePos;
	return point.AllMoreEqThan(0) && point.AllLessEqThan(renderTarget->GetSize());
}

Vector2 ViewportGUI::GetPosition() const 
{
	return imagePos;
}

Vector2 ViewportGUI::GetSize() const
{
	return renderTarget ? renderTarget->GetSize() : 0;
}
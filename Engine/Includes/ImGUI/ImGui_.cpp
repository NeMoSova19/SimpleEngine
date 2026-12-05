#include <ImGUI/ImGUI.hpp>
#include <Engine/Window/Window.hpp>
#include <Engine/Debug/PerformanceProfiler.hpp>
#include <Engine/Events/EventController.hpp>

void ShowDockSpace() {
	// Создаем главное окно, которое занимает весь экран
	static bool showDockSpace = true;
	if (showDockSpace) {
		ImGui::SetNextWindowPos(ImVec2(0, 0)); // Устанавливаем позицию в левый верхний угол
		ImGui::SetNextWindowSize(ImGui::GetIO().DisplaySize); // Устанавливаем размер окна равным размеру экрана

		// Убираем отступы и другие стили
		ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f); // Убираем скругление углов
		ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f); // Убираем границы
		ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f)); // Убираем внутренние отступы окна
		//ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(0.0f, 0.0f)); // Убираем отступы для виджетов
		ImGui::PushStyleVar(ImGuiStyleVar_DockingSeparatorSize, 0.0f); // Убираем разделители док-пространства


		// Делаем фон док-пространства прозрачным
		ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.0f, 0.0f, 0.0f, 0.0f));
		ImGui::PushStyleColor(ImGuiCol_::ImGuiCol_DockingEmptyBg, ImVec4(0.0f, 0.0f, 0.0f, 0.0f));

		ImGuiWindowFlags windowFlags = ImGuiWindowFlags_NoDocking | ImGuiWindowFlags_NoTitleBar |
			ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize |
			ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoBringToFrontOnFocus |
			ImGuiWindowFlags_NoNavFocus;

		ImGui::Begin("DockSpace", &showDockSpace, windowFlags);

		// Создаем DockSpace
		ImGuiID dockspaceID = ImGui::GetID("MyDockSpace");
		ImGui::DockSpace(dockspaceID, ImVec2(0.0f, 0.0f), ImGuiDockNodeFlags_None);

		ImGui::End();

		// Восстанавливаем стиль
		ImGui::PopStyleColor(2); // Возвращаем цвет фона
		ImGui::PopStyleVar(4);  // Возвращаем стиль
	}
}

void ImGui::DrawImGui()
{
	Window::allOpenedWindows.front()->BindAsRenderTarget();
	{
		PerformanceProfiler pp("OnGui");
		Window::allOpenedWindows.front()->MakeCurrent();
		ImGui_ImplOpenGL3_NewFrame();
		ImGui_ImplWin32_NewFrame();
		ImGui::NewFrame();
		ShowDockSpace();

		EventController::CallAllComponents<GraphicComponent>(
			[](std::shared_ptr<GraphicComponent> comp)
			{
				comp->OnGUI();
			});
	}
	Window::allOpenedWindows.front()->BindAsRenderTarget(false);
	}
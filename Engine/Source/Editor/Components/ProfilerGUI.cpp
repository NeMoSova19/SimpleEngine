#include <Editor/Components/ProfilerGUI.hpp>
#include <Engine/System/PerformanceProfiler.hpp>
#include <ImGUI/ImGUI.hpp>

void ProfilerGUI::Awake() {
	//IsActive = false;
}

void ProfilerGUI::OnGUI() {
	if (GetActive()) {
		// Заголовок окна и начальные настройки
		ImGui::Begin("Performance Profiler");

		// Для каждого события из профайлера создаем график
		for (auto& [event, data] : PerformanceProfiler::data) {
			// Сначала получаем все значения времени в виде массива для отображения
			std::vector<float> times;
			for (const auto& time : data.history) {
				times.push_back(time.count() / 1000000000.0f); // Перевод из наносекунд в секунды
			}

			// Параметры графика
			float avgTime = data.GetAvrTime();

			// Отображение среднего времени
			ImGui::Text("%s: %.6f s", event.c_str(), avgTime);

			// Отображение данных в виде графика
			if (!times.empty()) {
				//ImGui::PlotLines(event.c_str(), times.data(), static_cast<int>(times.size()), 0, nullptr, 0.0f, avgTime * 2, ImVec2(0, 100));
				ImGui::PlotLines(event.c_str(), times.data(), static_cast<int>(times.size()), 0, nullptr, 0.0f, std::max(0.001f, avgTime * 2), ImVec2(0, 100));
			}
			else {
				ImGui::Text("No data available for %s", event.c_str());
			}
		}

		ImGui::End();
	}
}
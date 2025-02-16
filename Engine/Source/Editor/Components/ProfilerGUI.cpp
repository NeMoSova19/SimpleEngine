#include <Editor/Components/ProfilerGUI.hpp>
#include <Engine/System/PerformanceProfiler.hpp>
#include <ImGUI/ImGUI.hpp>

void ProfilerGUI::Awake() {
	//IsActive = false;
}

void ProfilerGUI::OnGUI() {
	if (GetActive()) {
		// Заголовок окна и начальные настройки
		if (ImGui::Begin("Performance Profiler")) {
			// Для каждого события из профайлера создаем график
			for (auto& [event, data] : PerformanceProfiler::data) {
				// Сначала получаем все значения времени в виде массива для отображения
				std::vector<float> times;
				int min{ 99999999 },
					max{ -99999999 };
				for (const auto& time : data.history) {
					times.push_back(time.count() / 1000000000.0f); // Перевод из наносекунд в секунды
					max = std::max(max, int(times.back() * 1000));
					min = std::min(min, int(times.back() * 1000));
				}

				// Параметры графика
				float avgTime = data.GetAvrTime();
				for (auto& u : data.history) {
				}

				// Отображение среднего времени
				ImGui::Text(std::format("{:>15}: {:>3} ms {:>3} ns  | {:>3} max ms | {:>3} min ms", event, int(avgTime * 1000), int(avgTime * 1000000) % 1000, max, min).c_str());

				// Отображение данных в виде графика
				if (!times.empty()) {
					//ImGui::PlotLines(event.c_str(), times.data(), static_cast<int>(times.size()), 0, nullptr, 0.0f, avgTime * 2, ImVec2(0, 100));
					ImGui::PlotLines(std::format("####{}", event).c_str(), times.data(), static_cast<int>(times.size()), 0, nullptr, 0.0f, std::max(0.001f, avgTime * 2.5f), ImVec2(ImGui::GetContentRegionAvail().x, 100));
				}
				else {
					ImGui::Text("No data available for %s", event.c_str());
				}
			}
		}
		ImGui::End();
	}
}
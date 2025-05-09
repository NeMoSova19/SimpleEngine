#include <Editor/Components/Console.hpp>
#include <Engine/Debug/Logger.hpp>
#include <Engine/Window/Window.hpp>
#include <ImGUI/ImGUI.hpp>
#include <Engine/Core/GameObject.hpp>



void Console::OnGUI() {
    if (ImGui::Begin("Console")) {

        if (ImGui::Button("Clear")) {
            Logger::ClearHistory();
        }

        ImGui::Separator();

        ImGui::BeginChild("LogArea", ImVec2(0, 0));

        for (const auto& [data, count] : Logger::GetHistory()) {
            Text formatted_string;
            if (count.count > 1)
                formatted_string = std::format("{} {} ({})", data.time.string(), data.text.string(), count.count);
            else
                formatted_string = std::format("{} {}", data.time.string(), data.text.string());

            ImGui::TextColored({ data.color.r, data.color.g, data.color.b, 1.f }, formatted_string.u8string().c_str());

            // Показываем тултип при наведении
            if (ImGui::IsItemHovered() && !data.stackTrace.empty()) {
                ImGui::BeginTooltip();
                ImGui::TextUnformatted(data.stackTrace.u8string().c_str());
                ImGui::EndTooltip();
            }

            //ImGui::NewLine();
            ImGui::Dummy(ImVec2(0.0f, 4.0f));
        }

        if (ImGui::GetScrollY() >= ImGui::GetScrollMaxY()) {
            ImGui::SetScrollHereY(1.0f);
        }

        ImGui::EndChild();
    }
    ImGui::End();
}
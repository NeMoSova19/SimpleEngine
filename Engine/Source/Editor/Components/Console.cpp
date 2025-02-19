#include <Editor/Components/Console.hpp>
#include <Engine/System/Logger.hpp>
#include <Engine/Window/Windower.hpp>
#include <ImGUI/ImGUI.hpp>
#include <Engine/System/GameObject.hpp>



void Console::OnGUI() {
    if (ImGui::Begin("Console")) {

        //ImGui::SetWindowPos({ 0.f, Windower::GetSize().y - ImGui::GetWindowSize().y });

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

            ImGui::TextColored({ data.color.r / 255.f, data.color.g / 255.f, data.color.b / 255.f, 1.f }, formatted_string.u8string().c_str());
            ImGui::NewLine();
        }

        if (ImGui::GetScrollY() >= ImGui::GetScrollMaxY()) {
            ImGui::SetScrollHereY(1.0f);
        }

        ImGui::EndChild();
    }
    ImGui::End();
}
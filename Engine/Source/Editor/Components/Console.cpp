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

        ImGui::SameLine();

        if (ImGui::Button("Save dump")) {
            GameObject::PrintHierarchy();
        }

        ImGui::BeginChild("LogArea", ImVec2(0, 0));
        std::string formatted_string;

        for (const auto& [data, count] : Logger::GetHistory()) {
            if (count.count > 1)
                formatted_string = std::format("{} {} ({})", data.time.string(), data.text.u8string(), count.count);
            else
                formatted_string = std::format("{} {}", data.time.string(), data.text.u8string());

            ImGui::TextColored({ data.color.r / 255.f, data.color.g / 255.f, data.color.b / 255.f, 1.f }, formatted_string.c_str());
            ImGui::NewLine();
        }

        if (ImGui::GetScrollY() >= ImGui::GetScrollMaxY()) {
            ImGui::SetScrollHereY(1.0f);
        }

        ImGui::EndChild();
    }
    ImGui::End();
}
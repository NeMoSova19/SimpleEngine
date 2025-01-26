#include <Editor/Components/Console.hpp>
#include <Engine/System/Logger.hpp>
#include <Engine/Window/Windower.hpp>
#include <ImGUI/ImGUI.hpp>



void Console::OnGUI() {
    ImGui::Begin("Console", nullptr, ImGuiWindowFlags_NoMove);

    ImGui::SetWindowPos({ 0.f, Windower::GetSize().y - ImGui::GetWindowSize().y });

    if (ImGui::Button("Clear")) {
        Logger::ClearHistory();
    }

    ImGui::SameLine();

    if (ImGui::Button("Save dump")) {
        Logger::LogWarnST("Coming soon ...");
    }

    ImGui::BeginChild("LogArea", ImVec2(0, 0), true, ImGuiWindowFlags_AlwaysVerticalScrollbar);
    std::string formatted_string;

    for (const auto& [data, count] : Logger::GetHistory()) {
        if (count.count > 1)
            formatted_string = std::format("{} {} ({})", data.time.string(), data.text.string(), count.count);
        else
            formatted_string = std::format("{} {}", data.time.string(), data.text.string());

        ImGui::TextColored({ data.color.r / 255.f, data.color.g / 255.f, data.color.b / 255.f, 1.f }, formatted_string.c_str());
        ImGui::NewLine();
    }

    if (ImGui::GetScrollY() >= ImGui::GetScrollMaxY()) {
        ImGui::SetScrollHereY(1.0f);
    }

    ImGui::EndChild();
    ImGui::End();
}
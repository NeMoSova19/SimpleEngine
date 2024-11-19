#include <Editor/Components/Console.hpp>
#include <Engine/System/Logger.hpp>
#include <Engine/Window/Windower.hpp>
#include <ImGUI/ImGUI.hpp>


void Console::OnGUI() {
    ImGui::Begin("Console", nullptr, ImGuiWindowFlags_NoMove);

    ImGui::SetWindowPos({ 0.f, Windower::GetSize().y - ImGui::GetWindowSize().y });

    if (ImGui::Button("Clear")) {
        Logger::history.clear();
    }

    ImGui::SameLine();

    if (ImGui::Button("Save dump")) {
        Logger::LogWarnST("Coming soon ...");
    }

    ImGui::BeginChild("LogArea", ImVec2(0, 0), true, ImGuiWindowFlags_AlwaysVerticalScrollbar);

    for (const auto& u : Logger::history) {
        ImGui::TextColored({ u.color.r / 255.f, u.color.g / 255.f, u.color.b / 255.f, 1.f }, u.text.operator std::string().c_str());
        ImGui::NewLine();
    }

    if (ImGui::GetScrollY() >= ImGui::GetScrollMaxY()) {
        ImGui::SetScrollHereY(1.0f);
    }

    ImGui::EndChild();
    ImGui::End();
}
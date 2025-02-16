#include <Engine/System/StandartTypes.hpp>
#include <Engine/Window/Windower.hpp>
#include <Engine/Serialization/Function.hpp>

bool IsValidInputChar2(char c) {
    return std::isdigit(c) || c == '.' || c == ',' || c == '-' || c == '+';
}

void CustomInputFieldFloat2(Type type, const char* label, const char* uid, float* value, float step, float maxWidth)
{
    static int16_t skipNext{ 0 };

    ImGui::PushID(uid); // Уникальный ID для избежания конфликтов

    // Начинаем группу для объединения текста, поля ввода и слайдера
    ImGui::BeginGroup();


    ImVec2 textSize = ImGui::CalcTextSize(label);
    textSize.y += 6;

    // Временно задаём прозрачные цвета для кнопки
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0, 0, 0, 0));         // Прозрачный фон
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0, 0, 0, 0)); // Прозрачный при наведении
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0, 0, 0, 0));  // Прозрачный при нажатии

    ImGui::PushStyleVar(ImGuiStyleVar_ButtonTextAlign, ImVec2(-1.0f, 0.5f));
    ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(0.0f, 0.0f));
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(0.0f, 0.0f));

    ImGui::Button(label, textSize);

    ImGui::PopStyleColor(3);
    ImGui::PopStyleVar(3);

    if (ImGui::IsItemActive()) {
        ImGui::SetMouseCursor(ImGuiMouseCursor_ResizeEW);
        /////////////////////////////////////////////////////////
        auto& io = ImGui::GetIO();
        if (io.MousePos.x < 5) {
            sf::Mouse::setPosition({ (int)Windower::GetPosition().x + (int)io.DisplaySize.x - 15, (int)io.MousePos.y });
            skipNext = 2;
        }
        if (io.MousePos.x > Windower::GetPosition().x + io.DisplaySize.x - 5) {
            sf::Mouse::setPosition({ (int)Windower::GetPosition().x + 15, (int)io.MousePos.y });
            skipNext = 2;
        }
        float delta;
        if (skipNext == 1) {
            delta = 0;
        }
        else {
            delta = io.MouseDelta.x;
        }
        if (skipNext > 0) skipNext--;
        /////////////////////////////////////////////////////////
        delta *= std::abs(delta) * step;

        if (type.HasSetter()) {
            type.GetSetter()({ Type::GetTypeTemp(delta + *value) });
        }
        else {
            *value += delta;
        }
    }
    else if (ImGui::IsItemHovered()) {
        ImGui::SetMouseCursor(ImGuiMouseCursor_ResizeEW);
    }

    // Поле для ручного ввода
    ImGui::SameLine();
    std::string buf{ std::to_string(*value) };
    while (!buf.empty()) {
        if (buf.ends_with('0'))
        {
            buf.pop_back();
            continue;
        }
        if (buf.ends_with('.') || buf.ends_with(','))
        {
            buf += '0';
            break;
        }
        break;
    }
    if (buf.empty()) buf = '0';
    for (char c : buf) {
        if (c == ',')
        {
            c = '.';
            break;
        }
    }

    ImGui::PushItemWidth(maxWidth); // Устанавливаем максимальную ширину поля
    if (ImGui::InputText("##input", &buf, ImGuiInputTextFlags_CharsDecimal | ImGuiInputTextFlags_AutoSelectAll)) {

        std::string filtered;
        for (char c : buf) {
            if (IsValidInputChar2(c)) {
                filtered += c;
            }
        }

        try {
            float f = std::stof(filtered);

            if (type.HasSetter()) {
                type.GetSetter()({ Type::GetType(f) });
            }
            else {
                *value = f;
            }
        }
        catch (...) {}
    }
    ImGui::PopItemWidth(); // Восстанавливаем ширину

    // Завершаем группу
    ImGui::EndGroup();

    ImGui::PopID(); // Освобождаем уникальный ID
}

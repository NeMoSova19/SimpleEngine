#include "imguiEx.hpp"
#include <string>
#include <ImGUI/imgui.h>
#include <SFML/Window.hpp>
#include <Engine/Window/Windower.hpp>
#include <Engine/Serialization/Type.hpp>
#include <Engine/Serialization/Function.hpp>
#include <numeric>


bool IsValidInputChar(char c)
{
    return std::isdigit(c) || c == '.' || c == ',' || c == '-' || c == '+';
}

bool LabelTextUniversal(const char* label, const char* str_id, float* delta) {
    static Vector2 mPos;

    ImVec2 textSize = ImGui::CalcTextSize(label);
    textSize.y += 6;

    // Временно задаём прозрачные цвета для кнопки
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0, 0, 0, 0));        // Прозрачный фон
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0, 0, 0, 0)); // Прозрачный при наведении
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0, 0, 0, 0));  // Прозрачный при нажатии

    ImGui::PushStyleVar(ImGuiStyleVar_ButtonTextAlign, ImVec2(-1.0f, 0.5f));
    ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(0.0f, 0.0f));
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(0.0f, 0.0f));

    ImGui::Button((std::string(label) + str_id).c_str(), textSize);

    ImGui::PopStyleColor(3);
    ImGui::PopStyleVar(3);
    
    if (ImGui::IsItemDeactivated()) {
        sf::Mouse::setPosition(mPos);
    }

    if (ImGui::IsItemClicked(ImGuiMouseButton_Left)) {
        auto& io = ImGui::GetIO();
        mPos = sf::Mouse::getPosition();
    }

    if (ImGui::IsItemActive()) {
        ImGui::SetMouseCursor(ImGuiMouseCursor_None);
        Vector2 mPosN = sf::Mouse::getPosition();
        if (mPosN.x != mPos.x) {
            *delta = mPosN.x - mPos.x;
            sf::Mouse::setPosition(mPos);
            return true;
        }
        return false;
    }

    if (ImGui::IsItemHovered()) {
        ImGui::SetMouseCursor(ImGuiMouseCursor_::ImGuiMouseCursor_Hand);
    }

    return false;
}

void ImGui::LabelTextEx(const char* label, const char* str_id, float* value, float step, float min, float max)
{
    float delta;
    if (LabelTextUniversal(label, str_id, &delta)) {
        delta *= std::abs(delta) * step;
        *value = std::clamp(*value + delta, min, max);
    }
}

void ImGui::LabelTextEx(const char* label, const char* str_id, double* value, double step, double min, double max)
{
    float delta;
    if (LabelTextUniversal(label, str_id, &delta)) {
        delta *= std::abs(delta) * step;
        *value = std::clamp(*value + (double)delta, min, max);
    }
}

void ImGui::LabelTextEx(const char* label, const char* str_id, int8_t* value, int8_t step, int8_t min, int8_t max)
{
    float delta;
    if (LabelTextUniversal(label, str_id, &delta)) {
        delta *= step;
        if (delta > 0) {
            if (*value + delta >= *value) {
                if (*value + delta > max) *value = max;
                else *value += delta;
            }
            else {
                *value = max;
            }
        }
        else {
            if (*value + delta <= *value) {
                if (*value + delta < min) *value = min;
                else *value += delta;
            }
            else {
                *value = min;
            }
        }
    }
}

void ImGui::LabelTextEx(const char* label, const char* str_id, int16_t* value, int16_t step, int16_t min, int16_t max)
{
    float delta;
    if (LabelTextUniversal(label, str_id, &delta)) {
        delta *= step;
        if (delta > 0) {
            if (*value + delta >= *value) {
                if (*value + delta > max) *value = max;
                else *value += delta;
            }
            else {
                *value = max;
            }
        }
        else {
            if (*value + delta <= *value) {
                if (*value + delta < min) *value = min;
                else *value += delta;
            }
            else {
                *value = min;
            }
        }
    }
}

void ImGui::LabelTextEx(const char* label, const char* str_id, int32_t* value, int32_t step, int32_t min, int32_t max)
{
    float delta;
    if (LabelTextUniversal(label, str_id, &delta)) {
        delta *= step;
        if (delta > 0) {
            if (*value + delta >= *value) {
                if (*value + delta > max) *value = max;
                else *value += delta;
            }
            else {
                *value = max;
            }
        }
        else {
            if (*value + delta <= *value) {
                if (*value + delta < min) *value = min;
                else *value += delta;
            }
            else {
                *value = min;
            }
        }
    }
}

void ImGui::LabelTextEx(const char* label, const char* str_id, int64_t* value, int64_t step, int64_t min, int64_t max)
{
    float delta;
    if (LabelTextUniversal(label, str_id, &delta)) {
        delta *= step;
        if (delta > 0) {
            if (*value + delta >= *value) {
                if (*value + delta > max) *value = max;
                else *value += delta;
            }
            else {
                *value = max;
            }
        }
        else {
            if (*value + delta <= *value) {
                if (*value + delta < min) *value = min;
                else *value += delta;
            }
            else {
                *value = min;
            }
        }
    }
}

void ImGui::LabelTextEx(const char* label, const char* str_id, uint8_t* value, uint8_t step, uint8_t min, uint8_t max)
{
    float delta;
    if (LabelTextUniversal(label, str_id, &delta)) {
        delta *= step;
        if (delta > 0) {
            if (*value + delta >= *value) {
                if (*value + delta > max) *value = max;
                else *value += delta;
            }
            else {
                *value = max;
            }
        }
        else {
            if (*value + delta <= *value) {
                if (*value + delta < min) *value = min;
                else *value += delta;
            }
            else {
                *value = min;
            }
        }
    }
}

void ImGui::LabelTextEx(const char* label, const char* str_id, uint16_t* value, uint16_t step, uint16_t min, uint16_t max)
{
    float delta;
    if (LabelTextUniversal(label, str_id, &delta)) {
        delta *= step;
        if (delta > 0) {
            if (*value + delta >= *value) {
                if (*value + delta > max) *value = max;
                else *value += delta;
            }
            else {
                *value = max;
            }
        }
        else {
            if (*value + delta <= *value) {
                if (*value + delta < min) *value = min;
                else *value += delta;
            }
            else {
                *value = min;
            }
        }
    }
}

void ImGui::LabelTextEx(const char* label, const char* str_id, uint32_t* value, uint32_t step, uint32_t min, uint32_t max)
{
    float delta;
    if (LabelTextUniversal(label, str_id, &delta)) {
        delta *= step;
        if (delta > 0) {
            if (*value + delta >= *value) {
                if (*value + delta > max) *value = max;
                else *value += delta;
            }
            else {
                *value = max;
            }
        }
        else {
            if (*value + delta <= *value) {
                if (*value + delta < min) *value = min;
                else *value += delta;
            }
            else {
                *value = min;
            }
        }
    }
}

void ImGui::LabelTextEx(const char* label, const char* str_id, uint64_t* value, uint64_t step, uint64_t min, uint64_t max)
{
    float delta;
    if (LabelTextUniversal(label, str_id, &delta)) {
        delta *= step;
        if (delta > 0) {
            if (*value + delta >= *value) {
                if (*value + delta > max) *value = max;
                else *value += delta;
            }
            else {
                *value = max;
            }
        }
        else {
            if (*value + delta <= *value) {
                if (*value + delta < min) *value = min;
                else *value += delta;
            }
            else {
                *value = min;
            }
        }
    }
}




void ImGui::InputFieldEx(const char* str_id, float* value, float min, float max)
{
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

    if (ImGui::InputText(std::format("##InputFieldEx{}", str_id).c_str(), &buf, ImGuiInputTextFlags_CharsDecimal | ImGuiInputTextFlags_AutoSelectAll)) {

        try {
            *value = std::clamp(std::stof(buf), min, max);
        }
        catch (...) {}
    }
}

void ImGui::InputFieldEx(const char* str_id, double* value, double min, double max)
{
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

    if (ImGui::InputText(std::format("##InputFieldEx{}", str_id).c_str(), &buf, ImGuiInputTextFlags_CharsDecimal | ImGuiInputTextFlags_AutoSelectAll)) {

        try {
            *value = std::clamp(std::stod(buf), min, max);
        }
        catch (...) {}
    }
}

void ImGui::InputFieldEx(const char* str_id, int8_t* value, int8_t min, int8_t max)
{
    std::string buf{ std::to_string(*value) };

    if (ImGui::InputText(std::format("##InputFieldEx{}", str_id).c_str(), &buf, ImGuiInputTextFlags_CharsDecimal | ImGuiInputTextFlags_AutoSelectAll)) {

        try {
            *value = std::clamp(std::stoi(buf), (int)min, (int)max);
        }
        catch (...) {}
    }
}

void ImGui::InputFieldEx(const char* str_id, int16_t* value, int16_t min, int16_t max)
{
    std::string buf{ std::to_string(*value) };

    if (ImGui::InputText(std::format("##InputFieldEx{}", str_id).c_str(), &buf, ImGuiInputTextFlags_CharsDecimal | ImGuiInputTextFlags_AutoSelectAll)) {

        try {
            *value = std::clamp(std::stoi(buf), (int)min, (int)max);
        }
        catch (...) {}
    }
}

void ImGui::InputFieldEx(const char* str_id, int32_t* value, int32_t min, int32_t max)
{
    std::string buf{ std::to_string(*value) };

    if (ImGui::InputText(std::format("##InputFieldEx{}", str_id).c_str(), &buf, ImGuiInputTextFlags_CharsDecimal | ImGuiInputTextFlags_AutoSelectAll)) {

        try {
            *value = std::clamp(std::stoi(buf), min, max);
        }
        catch (...) {}
    }
}

void ImGui::InputFieldEx(const char* str_id, int64_t* value, int64_t min, int64_t max)
{
    std::string buf{ std::to_string(*value) };

    if (ImGui::InputText(std::format("##InputFieldEx{}", str_id).c_str(), &buf, ImGuiInputTextFlags_CharsDecimal | ImGuiInputTextFlags_AutoSelectAll)) {

        try {
            *value = std::clamp(std::stoll(buf), min, max);
        }
        catch (...) {}
    }
}

void ImGui::InputFieldEx(const char* str_id, uint8_t* value, uint8_t min, uint8_t max)
{
    std::string buf{ std::to_string(*value) };

    if (ImGui::InputText(std::format("##InputFieldEx{}", str_id).c_str(), &buf, ImGuiInputTextFlags_CharsDecimal | ImGuiInputTextFlags_AutoSelectAll)) {

        try {
            *value = std::clamp((uint32_t)std::stoul(buf), (uint32_t)min, (uint32_t)max);
        }
        catch (...) {}
    }
}

void ImGui::InputFieldEx(const char* str_id, uint16_t* value, uint16_t min, uint16_t max)
{
    std::string buf{ std::to_string(*value) };

    if (ImGui::InputText(std::format("##InputFieldEx{}", str_id).c_str(), &buf, ImGuiInputTextFlags_CharsDecimal | ImGuiInputTextFlags_AutoSelectAll)) {

        try {
            *value = std::clamp((uint32_t)std::stoul(buf), (uint32_t)min, (uint32_t)max);
        }
        catch (...) {}
    }
}

void ImGui::InputFieldEx(const char* str_id, uint32_t* value, uint32_t min, uint32_t max)
{
    std::string buf{ std::to_string(*value) };

    if (ImGui::InputText(std::format("##InputFieldEx{}", str_id).c_str(), &buf, ImGuiInputTextFlags_CharsDecimal | ImGuiInputTextFlags_AutoSelectAll)) {

        try {
            *value = std::clamp((uint32_t)std::stoul(buf), min, max);
        }
        catch (...) {}
    }
}

void ImGui::InputFieldEx(const char* str_id, uint64_t* value, uint64_t min, uint64_t max)
{
    std::string buf{ std::to_string(*value) };

    if (ImGui::InputText(std::format("##InputFieldEx{}", str_id).c_str(), &buf, ImGuiInputTextFlags_CharsDecimal | ImGuiInputTextFlags_AutoSelectAll)) {

        try {
            *value = std::clamp(std::stoull(buf), min, max);
        }
        catch (...) {}
    }
}


//template<typename T>
//void CustomInputFieldIntegral(const char* label, const char* uid, T* value, T min, T max, float maxWidth = 150.0f) {
//    static int16_t skipNext{ 0 };
//
//    ImGui::PushID(uid); // Уникальный ID для избежания конфликтов
//
//    // Начинаем группу для объединения текста, поля ввода и слайдера
//    ImGui::BeginGroup();
//
//
//    ImVec2 textSize = ImGui::CalcTextSize(label);
//    textSize.y += 6;
//
//    // Временно задаём прозрачные цвета для кнопки
//    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0, 0, 0, 0));         // Прозрачный фон
//    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0, 0, 0, 0)); // Прозрачный при наведении
//    ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0, 0, 0, 0));  // Прозрачный при нажатии
//
//    ImGui::PushStyleVar(ImGuiStyleVar_ButtonTextAlign, ImVec2(-1.0f, 0.5f));
//    ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(0.0f, 0.0f));
//    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(0.0f, 0.0f));
//
//    ImGui::Button(label, textSize);
//
//    ImGui::PopStyleColor(3);
//    ImGui::PopStyleVar(3);
//
//    if (ImGui::IsItemActive()) {
//        ImGui::SetMouseCursor(ImGuiMouseCursor_ResizeEW);
//        /////////////////////////////////////////////////////////
//        auto& io = ImGui::GetIO();
//        if (io.MousePos.x < 5) {
//            sf::Mouse::setPosition({ (int)Windower::GetPosition().x + (int)io.DisplaySize.x - 15, (int)io.MousePos.y });
//            skipNext = 2;
//        }
//        if (io.MousePos.x > Windower::GetPosition().x + io.DisplaySize.x - 5) {
//            sf::Mouse::setPosition({ (int)Windower::GetPosition().x + 15, (int)io.MousePos.y });
//            skipNext = 2;
//        }
//        int64_t delta;
//        if (skipNext == 1) {
//            delta = 0;
//        }
//        else {
//            delta = io.MouseDelta.x;
//        }
//        if (skipNext > 0) skipNext--;
//        /////////////////////////////////////////////////////////
//        delta *= std::abs(delta);
//        if (int64_t(*value) + delta < (int64_t)min) *value = min;
//        else if (int64_t(*value) + delta > (int64_t)max) *value = max;
//        else *value += delta;
//    }
//    else if (ImGui::IsItemHovered()) {
//        ImGui::SetMouseCursor(ImGuiMouseCursor_ResizeEW);
//    }
//
//    // Поле для ручного ввода
//    ImGui::NextColumn();
//    std::string s{ std::to_string(*value) };
//
//    ImGui::PushItemWidth(maxWidth); // Устанавливаем максимальную ширину поля
//    if (ImGui::InputText("##input", &s, ImGuiInputTextFlags_CharsDecimal | ImGuiInputTextFlags_AutoSelectAll)) {
//        int64_t val;
//        try {
//            val = std::stoll(s);
//            if (val < (int64_t)min) val = min;
//            if (val > (int64_t)max) val = max;
//            *value = (T)val;
//        }
//        catch (...) {}
//    }
//    ImGui::PopItemWidth(); // Восстанавливаем ширину
//
//    // Завершаем группу
//    ImGui::EndGroup();
//
//    ImGui::PopID(); // Освобождаем уникальный ID
//
//    ImGui::NextColumn();
//}
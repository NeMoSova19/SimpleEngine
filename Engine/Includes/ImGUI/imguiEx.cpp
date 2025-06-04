#include "imguiEx.hpp"
#include <string>
#include <ImGUI/imgui.h>
#include <Engine/Input/Mouse.hpp>
#include <Engine/Window/Window.hpp>
#include <Engine/Serialization/Type.hpp>
#include <Engine/Serialization/Function.hpp>
#include <Engine/Events/MouseModule.hpp>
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
        MouseModule::SetMouseWindowPos(mPos);
    }

    if (ImGui::IsItemClicked(ImGuiMouseButton_Left)) {
        auto& io = ImGui::GetIO();
        mPos = MouseModule::GetMouseWindowPos();
    }

    if (ImGui::IsItemActive()) {
        ImGui::SetMouseCursor(ImGuiMouseCursor_None);
        Vector2 mPosN = MouseModule::GetMouseWindowPos();
        if (mPosN.x != mPos.x) {
            *delta = mPosN.x - mPos.x;
            MouseModule::SetMouseWindowPos(mPos);
            return true;
        }
        return false;
    }

    if (ImGui::IsItemHovered()) {
        ImGui::SetMouseCursor(ImGuiMouseCursor_::ImGuiMouseCursor_Hand);
    }

    return false;
}

bool ImGui::LabelTextEx(const char* label, const char* str_id, float* value, float step, float min, float max)
{
    float delta;
    if (LabelTextUniversal(label, str_id, &delta)) {
        delta *= std::abs(delta) * step;
        *value = std::clamp(*value + delta, min, max);
        return true;
    }
    return false;
}

bool ImGui::LabelTextEx(const char* label, const char* str_id, double* value, double step, double min, double max)
{
    float delta;
    if (LabelTextUniversal(label, str_id, &delta)) {
        delta *= std::abs(delta) * step;
        *value = std::clamp(*value + (double)delta, min, max);
        return true;
    }
    return false;
}

bool ImGui::LabelTextEx(const char* label, const char* str_id, int8_t* value, int8_t step, int8_t min, int8_t max)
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
        return true;
    }
    return false;
}

bool ImGui::LabelTextEx(const char* label, const char* str_id, int16_t* value, int16_t step, int16_t min, int16_t max)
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
        return true;
    }
    return false;
}

bool ImGui::LabelTextEx(const char* label, const char* str_id, int32_t* value, int32_t step, int32_t min, int32_t max)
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
        return true;
    }
    return false;
}

bool ImGui::LabelTextEx(const char* label, const char* str_id, int64_t* value, int64_t step, int64_t min, int64_t max)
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
        return true;
    }
    return false;
}

bool ImGui::LabelTextEx(const char* label, const char* str_id, uint8_t* value, uint8_t step, uint8_t min, uint8_t max)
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
        return true;
    }
    return false;
}

bool ImGui::LabelTextEx(const char* label, const char* str_id, uint16_t* value, uint16_t step, uint16_t min, uint16_t max)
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
        return true;
    }
    return false;
}

bool ImGui::LabelTextEx(const char* label, const char* str_id, uint32_t* value, uint32_t step, uint32_t min, uint32_t max)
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
        return true;
    }
    return false;
}

bool ImGui::LabelTextEx(const char* label, const char* str_id, uint64_t* value, uint64_t step, uint64_t min, uint64_t max)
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
        return true;
    }
    return false;
}




bool ImGui::InputFieldEx(const char* str_id, float* value, float min, float max)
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

    if (ImGui::InputText(std::format("##InputFieldEx{}", str_id).c_str(), &buf, ImGuiInputTextFlags_CharsDecimal | ImGuiInputTextFlags_AutoSelectAll | ImGuiInputTextFlags_CallbackEdit)) {

        try {
            *value = std::clamp(std::stof(buf), min, max);
        }
        catch (...) {}
        return true;
    }
    return false;
}

bool ImGui::InputFieldEx(const char* str_id, double* value, double min, double max)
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

    if (ImGui::InputText(std::format("##InputFieldEx{}", str_id).c_str(), &buf, ImGuiInputTextFlags_CharsDecimal | ImGuiInputTextFlags_AutoSelectAll | ImGuiInputTextFlags_CallbackEdit)) {

        try {
            *value = std::clamp(std::stod(buf), min, max);
        }
        catch (...) {}
        return true;
    }
    return false;
}

bool ImGui::InputFieldEx(const char* str_id, int8_t* value, int8_t min, int8_t max)
{
    std::string buf{ std::to_string(*value) };

    if (ImGui::InputText(std::format("##InputFieldEx{}", str_id).c_str(), &buf, ImGuiInputTextFlags_CharsDecimal | ImGuiInputTextFlags_AutoSelectAll)) {

        try {
            *value = std::clamp(std::stoi(buf), (int)min, (int)max);
        }
        catch (...) {}
        return true;
    }
    return false;
}

bool ImGui::InputFieldEx(const char* str_id, int16_t* value, int16_t min, int16_t max)
{
    std::string buf{ std::to_string(*value) };

    if (ImGui::InputText(std::format("##InputFieldEx{}", str_id).c_str(), &buf, ImGuiInputTextFlags_CharsDecimal | ImGuiInputTextFlags_AutoSelectAll)) {

        try {
            *value = std::clamp(std::stoi(buf), (int)min, (int)max);
        }
        catch (...) {}
        return true;
    }
    return false;
}

bool ImGui::InputFieldEx(const char* str_id, int32_t* value, int32_t min, int32_t max)
{
    std::string buf{ std::to_string(*value) };

    if (ImGui::InputText(std::format("##InputFieldEx{}", str_id).c_str(), &buf, ImGuiInputTextFlags_CharsDecimal | ImGuiInputTextFlags_AutoSelectAll)) {

        try {
            *value = std::clamp(std::stoi(buf), min, max);
        }
        catch (...) {}
        return true;
    }
    return false;
}

bool ImGui::InputFieldEx(const char* str_id, int64_t* value, int64_t min, int64_t max)
{
    std::string buf{ std::to_string(*value) };

    if (ImGui::InputText(std::format("##InputFieldEx{}", str_id).c_str(), &buf, ImGuiInputTextFlags_CharsDecimal | ImGuiInputTextFlags_AutoSelectAll)) {

        try {
            *value = std::clamp(std::stoll(buf), min, max);
        }
        catch (...) {}
        return true;
    }
    return false;
}

bool ImGui::InputFieldEx(const char* str_id, uint8_t* value, uint8_t min, uint8_t max)
{
    std::string buf{ std::to_string(*value) };

    if (ImGui::InputText(std::format("##InputFieldEx{}", str_id).c_str(), &buf, ImGuiInputTextFlags_CharsDecimal | ImGuiInputTextFlags_AutoSelectAll)) {

        try {
            *value = std::clamp((uint32_t)std::stoul(buf), (uint32_t)min, (uint32_t)max);
        }
        catch (...) {}
        return true;
    }
    return false;
}

bool ImGui::InputFieldEx(const char* str_id, uint16_t* value, uint16_t min, uint16_t max)
{
    std::string buf{ std::to_string(*value) };

    if (ImGui::InputText(std::format("##InputFieldEx{}", str_id).c_str(), &buf, ImGuiInputTextFlags_CharsDecimal | ImGuiInputTextFlags_AutoSelectAll)) {

        try {
            *value = std::clamp((uint32_t)std::stoul(buf), (uint32_t)min, (uint32_t)max);
        }
        catch (...) {}
        return true;
    }
    return false;
}

bool ImGui::InputFieldEx(const char* str_id, uint32_t* value, uint32_t min, uint32_t max)
{
    std::string buf{ std::to_string(*value) };

    if (ImGui::InputText(std::format("##InputFieldEx{}", str_id).c_str(), &buf, ImGuiInputTextFlags_CharsDecimal | ImGuiInputTextFlags_AutoSelectAll)) {

        try {
            *value = std::clamp((uint32_t)std::stoul(buf), min, max);
        }
        catch (...) {}
        return true;
    }
    return false;
}

bool ImGui::InputFieldEx(const char* str_id, uint64_t* value, uint64_t min, uint64_t max)
{
    std::string buf{ std::to_string(*value) };

    if (ImGui::InputText(std::format("##InputFieldEx{}", str_id).c_str(), &buf, ImGuiInputTextFlags_CharsDecimal | ImGuiInputTextFlags_AutoSelectAll)) {

        try {
            *value = std::clamp(std::stoull(buf), min, max);
        }
        catch (...) {}
        return true;
    }
    return false;
}



















// with Type









bool ImGui::LabelTextEx(const char* label, const char* str_id, Type& val, size_t id, float step, float min, float max)
{
    float delta;
    void* ptr = (void*)id;
    if (LabelTextUniversal(label, str_id, &delta)) {
        delta *= std::abs(delta) * step;
        float value;
        
        if (val._getter) {
            value = val._getter->Apply({Type::GetType(ptr)}).Get<float>();
        }
        else {
            value = val.Get<float>();
        }
        
        value = std::clamp(value + delta, min, max);
        
        if (val._setter) {
            val._setter->Apply({ Type::GetType(ptr), Type::GetType(value)});
        }
        else {
            val.Get<float>() = value;
        }
        return true;
    }
    return false;
}

bool ImGui::LabelTextEx(const char* label, const char* str_id, Type& val, size_t id, double step, double min, double max)
{
    float delta;
    void* ptr = (void*)id;
    if (LabelTextUniversal(label, str_id, &delta)) {
        delta *= std::abs(delta) * step;
        double value;

        if (val._getter) {
            value = val._getter->Apply({ Type::GetType(ptr) }).Get<double>();
        }
        else {
            value = val.Get<double>();
        }

        value = std::clamp(value + (double)delta, min, max);

        if (val._setter) {
            val._setter->Apply({ Type::GetType(ptr), Type::GetType(value) });
        }
        else {
            val.Get<double>() = value;
        }
        return true;
    }
    return false;
}

//bool ImGui::LabelTextEx(const char* label, const char* str_id, Type& val, size_t id, int8_t step, int8_t min, int8_t max)
//{
//    float delta;
//    if (LabelTextUniversal(label, str_id, &delta)) {
//        delta *= step;
//        if (delta > 0) {
//            if (*value + delta >= *value) {
//                if (*value + delta > max) *value = max;
//                else *value += delta;
//            }
//            else {
//                *value = max;
//            }
//        }
//        else {
//            if (*value + delta <= *value) {
//                if (*value + delta < min) *value = min;
//                else *value += delta;
//            }
//            else {
//                *value = min;
//            }
//        }
//    }
//}
//
//bool ImGui::LabelTextEx(const char* label, const char* str_id, Type& val, size_t id, int16_t step, int16_t min, int16_t max)
//{
//    float delta;
//    if (LabelTextUniversal(label, str_id, &delta)) {
//        delta *= step;
//        if (delta > 0) {
//            if (*value + delta >= *value) {
//                if (*value + delta > max) *value = max;
//                else *value += delta;
//            }
//            else {
//                *value = max;
//            }
//        }
//        else {
//            if (*value + delta <= *value) {
//                if (*value + delta < min) *value = min;
//                else *value += delta;
//            }
//            else {
//                *value = min;
//            }
//        }
//    }
//}
//
//bool ImGui::LabelTextEx(const char* label, const char* str_id, Type& val, size_t id, int32_t step, int32_t min, int32_t max)
//{
//    float delta;
//    if (LabelTextUniversal(label, str_id, &delta)) {
//        delta *= step;
//        if (delta > 0) {
//            if (*value + delta >= *value) {
//                if (*value + delta > max) *value = max;
//                else *value += delta;
//            }
//            else {
//                *value = max;
//            }
//        }
//        else {
//            if (*value + delta <= *value) {
//                if (*value + delta < min) *value = min;
//                else *value += delta;
//            }
//            else {
//                *value = min;
//            }
//        }
//    }
//}
//
//bool ImGui::LabelTextEx(const char* label, const char* str_id, Type& val, size_t id, int64_t step, int64_t min, int64_t max)
//{
//    float delta;
//    if (LabelTextUniversal(label, str_id, &delta)) {
//        delta *= step;
//        if (delta > 0) {
//            if (*value + delta >= *value) {
//                if (*value + delta > max) *value = max;
//                else *value += delta;
//            }
//            else {
//                *value = max;
//            }
//        }
//        else {
//            if (*value + delta <= *value) {
//                if (*value + delta < min) *value = min;
//                else *value += delta;
//            }
//            else {
//                *value = min;
//            }
//        }
//    }
//}
//
//bool ImGui::LabelTextEx(const char* label, const char* str_id, Type& val, size_t id, uint8_t step, uint8_t min, uint8_t max)
//{
//    float delta;
//    if (LabelTextUniversal(label, str_id, &delta)) {
//        delta *= step;
//        if (delta > 0) {
//            if (*value + delta >= *value) {
//                if (*value + delta > max) *value = max;
//                else *value += delta;
//            }
//            else {
//                *value = max;
//            }
//        }
//        else {
//            if (*value + delta <= *value) {
//                if (*value + delta < min) *value = min;
//                else *value += delta;
//            }
//            else {
//                *value = min;
//            }
//        }
//    }
//}
//
//bool ImGui::LabelTextEx(const char* label, const char* str_id, Type& val, size_t id, uint16_t step, uint16_t min, uint16_t max)
//{
//    float delta;
//    if (LabelTextUniversal(label, str_id, &delta)) {
//        delta *= step;
//        if (delta > 0) {
//            if (*value + delta >= *value) {
//                if (*value + delta > max) *value = max;
//                else *value += delta;
//            }
//            else {
//                *value = max;
//            }
//        }
//        else {
//            if (*value + delta <= *value) {
//                if (*value + delta < min) *value = min;
//                else *value += delta;
//            }
//            else {
//                *value = min;
//            }
//        }
//    }
//}
//
//bool ImGui::LabelTextEx(const char* label, const char* str_id, Type& val, size_t id, uint32_t step, uint32_t min, uint32_t max)
//{
//    float delta;
//    if (LabelTextUniversal(label, str_id, &delta)) {
//        delta *= step;
//        if (delta > 0) {
//            if (*value + delta >= *value) {
//                if (*value + delta > max) *value = max;
//                else *value += delta;
//            }
//            else {
//                *value = max;
//            }
//        }
//        else {
//            if (*value + delta <= *value) {
//                if (*value + delta < min) *value = min;
//                else *value += delta;
//            }
//            else {
//                *value = min;
//            }
//        }
//    }
//}
//
//bool ImGui::LabelTextEx(const char* label, const char* str_id, Type& val, size_t id, uint64_t step, uint64_t min, uint64_t max)
//{
//    float delta;
//    if (LabelTextUniversal(label, str_id, &delta)) {
//        delta *= step;
//        if (delta > 0) {
//            if (*value + delta >= *value) {
//                if (*value + delta > max) *value = max;
//                else *value += delta;
//            }
//            else {
//                *value = max;
//            }
//        }
//        else {
//            if (*value + delta <= *value) {
//                if (*value + delta < min) *value = min;
//                else *value += delta;
//            }
//            else {
//                *value = min;
//            }
//        }
//    }
//}




bool ImGui::InputFieldExF(const char* str_id, Type& val, size_t id, float min, float max)
{
    float value;
    void* ptr = (void*)id;
    if (val._getter) {
        value = val._getter->Apply({ Type::GetType(ptr) }).Get<float>();
    }
    else {
        value = val.Get<float>();
    }

    std::string buf{ std::to_string(value) };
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

    if (ImGui::InputText(std::format("##InputFieldEx{}", str_id).c_str(), &buf, ImGuiInputTextFlags_CharsDecimal | ImGuiInputTextFlags_AutoSelectAll | ImGuiInputTextFlags_CallbackEdit)) {

        try {
            value = std::clamp(std::stof(buf), min, max);

            if (val._setter) {
                val._setter->Apply({ Type::GetType(ptr), Type::GetType(value) });
            }
            else {
                val.Get<float>() = value;
            }
        }
        catch (...) {}
        return true;
    }
    return false;
}

bool ImGui::InputFieldExD(const char* str_id, Type& val, size_t id, double min, double max)
{
    double value;
    void* ptr = (void*)id;

    if (val._getter) {
        value = val._getter->Apply({ Type::GetType(ptr) }).Get<double>();
    }
    else {
        value = val.Get<double>();
    }

    std::string buf{ std::to_string(value) };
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

    if (ImGui::InputText(std::format("##InputFieldEx{}", str_id).c_str(), &buf, ImGuiInputTextFlags_CharsDecimal | ImGuiInputTextFlags_AutoSelectAll | ImGuiInputTextFlags_CallbackEdit)) {

        try {
            value = std::clamp(std::stod(buf), min, max);

            if (val._setter) {
                val._setter->Apply({ Type::GetType(ptr), Type::GetType(value) });
            }
            else {
                val.Get<double>() = value;
            }
        }
        catch (...) {}
        return true;
    }
    return false;
}

//bool ImGui::InputFieldEx(const char* str_id, Type& val, size_t id, int8_t min, int8_t max)
//{
//    std::string buf{ std::to_string(*value) };
//
//    if (ImGui::InputText(std::format("##InputFieldEx{}", str_id).c_str(), &buf, ImGuiInputTextFlags_CharsDecimal | ImGuiInputTextFlags_AutoSelectAll)) {
//
//        try {
//            *value = std::clamp(std::stoi(buf), (int)min, (int)max);
//        }
//        catch (...) {}
//    }
//}
//
//bool ImGui::InputFieldEx(const char* str_id, Type& val, size_t id, int16_t min, int16_t max)
//{
//    std::string buf{ std::to_string(*value) };
//
//    if (ImGui::InputText(std::format("##InputFieldEx{}", str_id).c_str(), &buf, ImGuiInputTextFlags_CharsDecimal | ImGuiInputTextFlags_AutoSelectAll)) {
//
//        try {
//            *value = std::clamp(std::stoi(buf), (int)min, (int)max);
//        }
//        catch (...) {}
//    }
//}
//
//bool ImGui::InputFieldEx(const char* str_id, Type& val, size_t id, int32_t min, int32_t max)
//{
//    std::string buf{ std::to_string(*value) };
//
//    if (ImGui::InputText(std::format("##InputFieldEx{}", str_id).c_str(), &buf, ImGuiInputTextFlags_CharsDecimal | ImGuiInputTextFlags_AutoSelectAll)) {
//
//        try {
//            *value = std::clamp(std::stoi(buf), min, max);
//        }
//        catch (...) {}
//    }
//}
//
//bool ImGui::InputFieldEx(const char* str_id, Type& val, size_t id, int64_t min, int64_t max)
//{
//    std::string buf{ std::to_string(*value) };
//
//    if (ImGui::InputText(std::format("##InputFieldEx{}", str_id).c_str(), &buf, ImGuiInputTextFlags_CharsDecimal | ImGuiInputTextFlags_AutoSelectAll)) {
//
//        try {
//            *value = std::clamp(std::stoll(buf), min, max);
//        }
//        catch (...) {}
//    }
//}
//
//bool ImGui::InputFieldEx(const char* str_id, Type& val, size_t id, uint8_t min, uint8_t max)
//{
//    std::string buf{ std::to_string(*value) };
//
//    if (ImGui::InputText(std::format("##InputFieldEx{}", str_id).c_str(), &buf, ImGuiInputTextFlags_CharsDecimal | ImGuiInputTextFlags_AutoSelectAll)) {
//
//        try {
//            *value = std::clamp((uint32_t)std::stoul(buf), (uint32_t)min, (uint32_t)max);
//        }
//        catch (...) {}
//    }
//}
//
//bool ImGui::InputFieldEx(const char* str_id, Type& val, size_t id, uint16_t min, uint16_t max)
//{
//    std::string buf{ std::to_string(*value) };
//
//    if (ImGui::InputText(std::format("##InputFieldEx{}", str_id).c_str(), &buf, ImGuiInputTextFlags_CharsDecimal | ImGuiInputTextFlags_AutoSelectAll)) {
//
//        try {
//            *value = std::clamp((uint32_t)std::stoul(buf), (uint32_t)min, (uint32_t)max);
//        }
//        catch (...) {}
//    }
//}
//
//bool ImGui::InputFieldEx(const char* str_id, Type& val, size_t id, uint32_t min, uint32_t max)
//{
//    std::string buf{ std::to_string(*value) };
//
//    if (ImGui::InputText(std::format("##InputFieldEx{}", str_id).c_str(), &buf, ImGuiInputTextFlags_CharsDecimal | ImGuiInputTextFlags_AutoSelectAll)) {
//
//        try {
//            *value = std::clamp((uint32_t)std::stoul(buf), min, max);
//        }
//        catch (...) {}
//    }
//}
//
//bool ImGui::InputFieldEx(const char* str_id, Type& val, size_t id, uint64_t min, uint64_t max)
//{
//    std::string buf{ std::to_string(*value) };
//
//    if (ImGui::InputText(std::format("##InputFieldEx{}", str_id).c_str(), &buf, ImGuiInputTextFlags_CharsDecimal | ImGuiInputTextFlags_AutoSelectAll)) {
//
//        try {
//            *value = std::clamp(std::stoull(buf), min, max);
//        }
//        catch (...) {}
//    }
//}



























void ImGui::DrawNull(const std::string& name) {
    ImGui::TableNextRow();
    ImGui::TableSetColumnIndex(0);
    ImGui::TextUnformatted(name.c_str());
    ImGui::TableSetColumnIndex(1);
    ImGui::TextUnformatted("Null");
}

void ImGui::DrawIntegral(const std::string& name, Type& var, size_t id) {
    // unsigned
    if (var.type->is_unsigned) {
        switch (var.type->size_in_bytes) {
        case 1: {
            ImGui::TableNextRow(); ImGui::TableSetColumnIndex(0);
            ImGui::LabelTextEx(name.c_str(), std::format("##{}", id).c_str(), &var.Get<uint8_t>());
            ImGui::TableSetColumnIndex(1);
            ImGui::InputFieldEx(std::format("##{}{}", name, id).c_str(), &var.Get<uint8_t>());
            return;
        }
        case 2: {
            ImGui::TableNextRow(); ImGui::TableSetColumnIndex(0);
            ImGui::LabelTextEx(name.c_str(), std::format("##{}", id).c_str(), &var.Get<uint16_t>());
            ImGui::TableSetColumnIndex(1);
            ImGui::InputFieldEx(std::format("##{}{}", name, id).c_str(), &var.Get<uint16_t>());
            return;
        }
        case 4: {
            ImGui::TableNextRow(); ImGui::TableSetColumnIndex(0);
            ImGui::LabelTextEx(name.c_str(), std::format("##{}", id).c_str(), &var.Get<uint32_t>());
            ImGui::TableSetColumnIndex(1);
            ImGui::InputFieldEx(std::format("##{}{}", name, id).c_str(), &var.Get<uint32_t>());
            return;
        }
        case 8: {
            ImGui::TableNextRow(); ImGui::TableSetColumnIndex(0);
            ImGui::LabelTextEx(name.c_str(), std::format("##{}", id).c_str(), &var.Get<uint64_t>());
            ImGui::TableSetColumnIndex(1);
            ImGui::InputFieldEx(std::format("##{}{}", name, id).c_str(), &var.Get<uint64_t>());
            return;
        }
        }
    }
    // signed
    switch (var.type->size_in_bytes) {
    case 1: {
        ImGui::TableNextRow(); ImGui::TableSetColumnIndex(0);
        ImGui::LabelTextEx(name.c_str(), std::format("##{}", id).c_str(), &var.Get<int8_t>());
        ImGui::TableSetColumnIndex(1);
        ImGui::InputFieldEx(std::format("##{}{}", name, id).c_str(), &var.Get<int8_t>());
        return;
    }
    case 2: {
        ImGui::TableNextRow(); ImGui::TableSetColumnIndex(0);
        ImGui::LabelTextEx(name.c_str(), std::format("##{}", id).c_str(), &var.Get<int16_t>());
        ImGui::TableSetColumnIndex(1);
        ImGui::InputFieldEx(std::format("##{}{}", name, id).c_str(), &var.Get<int16_t>());
        return;
    }
    case 4: {
        ImGui::TableNextRow(); ImGui::TableSetColumnIndex(0);
        ImGui::LabelTextEx(name.c_str(), std::format("##{}", id).c_str(), &var.Get<int32_t>());
        ImGui::TableSetColumnIndex(1);
        ImGui::InputFieldEx(std::format("##{}{}", name, id).c_str(), &var.Get<int32_t>());
        return;
    }
    case 8: {
        ImGui::TableNextRow(); ImGui::TableSetColumnIndex(0);
        ImGui::LabelTextEx(name.c_str(), std::format("##{}", id).c_str(), &var.Get<int64_t>());
        ImGui::TableSetColumnIndex(1);
        ImGui::InputFieldEx(std::format("##{}{}", name, id).c_str(), &var.Get<int64_t>());
        return;
    }
    }
}

void ImGui::DrawFloat(const std::string& name, Type& var, size_t id) {
    ImGui::TableNextRow(); ImGui::TableSetColumnIndex(0);
    if (var.type->size_in_bytes == 4) {
        ImGui::LabelTextEx(name.c_str(), std::format("##{}", id).c_str(), var, id, 0.01f);
    }
    else {
        ImGui::LabelTextEx(name.c_str(), std::format("##{}", id).c_str(), var, id, 0.01);
    }
    ImGui::TableSetColumnIndex(1);
    if (var.type->size_in_bytes == 4) {
        ImGui::InputFieldExF(std::format("##{}{}", name, id).c_str(), var, id);
    }
    else {
        ImGui::InputFieldExD(std::format("##{}{}", name, id).c_str(), var, id);
    }
}

void ImGui::DrawBool(const std::string& name, Type& var, size_t id) {
    ImGui::TableNextRow();
    ImGui::TableSetColumnIndex(0);
    ImGui::TextUnformatted(name.c_str());
    ImGui::TableSetColumnIndex(1);
    if (var._setter) {
        bool b = var.Get<bool>();
        if (ImGui::Checkbox(std::format("##{}{}", name, id).c_str(), &b)) {
            var._setter->Apply({ Type::GetTypeTemp((void*)id), Type::GetTypeTemp(b) });
        }
    }
    else {
        ImGui::Checkbox(std::format("##{}{}", name, id).c_str(), &var.Get<bool>());
    }
}

void ImGui::DrawPair(const std::string& name, Type& var, size_t id) {
    ImGui::TableNextRow(); ImGui::TableSetColumnIndex(0);
    ImGui::TextUnformatted(name.c_str());
    ImGui::TableSetColumnIndex(1);
    ImGui::TextUnformatted("Pair");
}

void ImGui::DrawRawPointer(const std::string& name, Type& var, size_t id) {
    ImGui::TableNextRow(); ImGui::TableSetColumnIndex(0);
    ImGui::TextUnformatted(name.c_str());
    ImGui::TableSetColumnIndex(1);
    ImGui::TextUnformatted("RawPointer");
}

void ImGui::DrawSmartPointer(const std::string& name, Type& var, size_t id) {
    ImGui::TableNextRow(); ImGui::TableSetColumnIndex(0);
    ImGui::TextUnformatted(name.c_str());
    ImGui::TableSetColumnIndex(1);
    auto ci = StaticClassInfo::GetInfo(var.type->pointer_type_id);
    if (ci && ci->inspectorViewPtr) {
        ci->inspectorViewPtr(var, name, id);
    }
    else {
        ImGui::Button(std::format("[{}]##{}", var.type->pointer_type_name, var.GetAddress()).c_str());
    }
}

void ImGui::DrawEnum(const std::string& name, Type& var, size_t id) {
    ImGui::TableNextRow(); ImGui::TableSetColumnIndex(0);
    ImGui::TextUnformatted(name.c_str());
    ImGui::TableSetColumnIndex(1);
    ImGui::TextUnformatted("Enum");
}

void ImGui::DrawChar(const std::string& name, Type& var, size_t id) {
    ImGui::TableNextRow(); ImGui::TableSetColumnIndex(0);
    ImGui::TextUnformatted(name.c_str());
    ImGui::TableSetColumnIndex(1);
    ImGui::PushItemWidth(ImGui::GetFrameHeight());
    if (var.type->char_type == concepts::CharType::ansi) {
        std::string buf{ var.Get<char>() };
        if (ImGui::InputText(std::format("##{}{}", name, id).c_str(), &buf, ImGuiInputTextFlags_EnterReturnsTrue)) {
            if (!buf.empty()) var.Get<char>() = buf[0];
        }
    }
    else {
        ImGui::TextUnformatted("unsupported char type");
    }
}

void ImGui::DrawString(const std::string& name, Type& var, size_t id) {
    ImGui::TableNextRow(); ImGui::TableSetColumnIndex(0);
    ImGui::TextUnformatted(name.c_str());
    ImGui::TableSetColumnIndex(1);
    if (var.type->string_type == concepts::CharType::ansi) {
        ImGui::InputText(std::format("##{}{}", name, id).c_str(), &var.Get<std::string>());
    }
    else {
        ImGui::TextUnformatted("unsupported string type");
    }
}

void ImGui::DrawIterableSimple(const std::string& name, Type& var, size_t id) {
    ImGui::TableNextRow(); ImGui::TableSetColumnIndex(0);
    ImGui::TextUnformatted(name.c_str());
    ImGui::TableSetColumnIndex(1);
    // упрощённый рендеринг для iterable
    //ImGui::TextUnformatted("[Iterable]");
    ImGui::Indent();
    size_t i = 0;
    var.Iterate([&i, id](Type t) 
        {
            ImGui::DrawTypeVariable(std::to_string(i++), t, id);
        });
    // можно добавить логику элементов здесь
    ImGui::Unindent();
    ImGui::Separator();
}

void ImGui::DrawIterablePair(const std::string& name, Type& var, size_t id) {
    ImGui::TableNextRow(); ImGui::TableSetColumnIndex(0);
    ImGui::TextUnformatted(name.c_str());
    ImGui::TableSetColumnIndex(1);
    // упрощённый рендеринг пары
    ImGui::TextUnformatted("[IterablePair]");
    ImGui::Unindent();
    ImGui::Separator();
}

void ImGui::DrawObject(const std::string& name, Type& var, size_t id) {
    ImGui::TableNextRow(); ImGui::TableSetColumnIndex(0);
    ImGui::TextUnformatted(name.c_str());
    ImGui::TableSetColumnIndex(1);
    void* objPtr = var.ptr;
    auto ci = StaticClassInfo::GetInfo(var.type->hash_code);
    if (ci->inspectorView) {
        ci->inspectorView(var, name, id);
    }
    else {
        ImGui::Indent();
        // вложенные свойства объекта
        for (auto& p : ci->properties) {
            Type t = p.GetType(objPtr);
            DrawTypeVariable(p.name, t, (size_t)objPtr);
        }
        ImGui::Unindent();
        ImGui::Separator();
    }
}

void ImGui::DrawFunctions(const std::string& name, Function f) {
    ImGui::TableNextRow(); ImGui::TableSetColumnIndex(0);
    ImGui::TextUnformatted(name.c_str());
    ImGui::TableSetColumnIndex(1);
    ImGui::TextUnformatted("No data");
}

void ImGui::DrawTypeVariable(const std::string& name, Type& var, size_t id) {
    if (var.type->is_bool) { DrawBool(name, var, id); }
    else if (var.type->char_type != concepts::CharType::none) { DrawChar(name, var, id); }
    else if (var.type->is_integral) { DrawIntegral(name, var, id); }
    else if (var.type->is_floating_point) { DrawFloat(name, var, id); }
    else if (var.type->is_pair) { DrawPair(name, var, id); }
    else if (var.type->is_raw_pointer) { DrawRawPointer(name, var, id); }
    else if (var.type->is_smart_pointer) { DrawSmartPointer(name, var, id); }
    else if (var.type->is_enum) { DrawEnum(name, var, id); }
    else if (StaticClassInfo::HasType(var.type->hash_code)) { DrawObject(name, var, id); }
    else if (var.type->string_type != concepts::CharType::none) { DrawString(name, var, id); }
    else if (var.type->has_begin_end) {
        if (!var.type->returns_pair) DrawIterableSimple(name, var, id);
        else                          DrawIterablePair(name, var, id);
    }
    else {
        ImGui::TableNextRow(); ImGui::TableSetColumnIndex(0);
        ImGui::TextUnformatted(name.c_str());
        ImGui::TableSetColumnIndex(1);
        ImGui::TextUnformatted(var.type->type_name.c_str());
    }
}
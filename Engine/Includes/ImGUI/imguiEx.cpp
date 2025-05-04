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
    Object* ptr = (Object*)id;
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
    Object* ptr = (Object*)id;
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
    Object* ptr = (Object*)id;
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
    Object* ptr = (Object*)id;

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
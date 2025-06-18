#include "imguiEx.hpp"
#include <string>
#include <ImGUI/imgui.h>
#include <Engine/Input/Mouse.hpp>
#include <Engine/Window/Window.hpp>
#include <Engine/Serialization/Type.hpp>
#include <Engine/Serialization/Function.hpp>
#include <Engine/Events/MouseModule.hpp>
#include <numeric>
#include <Engine/Debug/Logger.hpp>
#include <Editor/Components/CommandHistory.hpp>


class InspectorEditCommand : public ICommand {
public:
    InspectorEditCommand(std::deque<std::string> const& path, const Json& from, const Json& to)
        : path(path), from(from), to(to) {
    }

    void Execute() override {
        auto copy_path = path;
        size_t hash = std::stoull(copy_path.front()); copy_path.pop_front();
        std::string uuid = copy_path.front(); copy_path.pop_front();

        if (UUIDObject::HasObjectByUUID(uuid)) {
            auto comp = UUIDObject::GetObjectByUUID<Component>(uuid);
            auto sci = StaticClassInfo::GetInfo(hash);
            auto derived = sci->cast_to_derived_from_component(comp);
            
            Type setter;
            bool hasSetter = StaticClassInfo::FindTypeWithSetter(sci, derived, copy_path, setter);
            
            if (hasSetter) {
                Type copy;
                if (setter._getter) {
                    copy = setter._getter->Apply({ Type::GetTypeTemp(derived.get()) });
                }
                else {
                    copy = setter.Copy();
                }
                Json data = copy.ToJson();
                Json* current = &data;
                while (!copy_path.empty()) {
                    std::string name = copy_path.front();
                    copy_path.pop_front();
                    current = &(*current)[name];
                }
                *current = to;
                copy.FromJson(data);

                setter._setter->Apply({ Type::GetTypeTemp(derived.get()), copy });
            }
            else {
                setter.type->_from_json(setter.ptr, to, 0);
            }
        }
    }

    void Unexecute() override {
        auto copy_path = path;
        size_t hash = std::stoull(copy_path.front()); copy_path.pop_front();
        std::string uuid = copy_path.front(); copy_path.pop_front();

        if (UUIDObject::HasObjectByUUID(uuid)) {
            auto comp = UUIDObject::GetObjectByUUID<Component>(uuid);
            auto sci = StaticClassInfo::GetInfo(hash);
            auto derived = sci->cast_to_derived_from_component(comp);

            Type setter;
            bool hasSetter = StaticClassInfo::FindTypeWithSetter(sci, derived, copy_path, setter);

            if (hasSetter) {
                Type copy;
                if (setter._getter) {
                    copy = setter._getter->Apply({ Type::GetTypeTemp(derived.get()) });
                }
                else {
                    copy = setter.Copy();
                }
                Json data = copy.ToJson();
                Json* current = &data;
                while (!copy_path.empty()) {
                    std::string name = copy_path.front();
                    copy_path.pop_front();
                    current = &(*current)[name];
                }
                *current = from;
                copy.FromJson(data);
                
                setter._setter->Apply({ Type::GetTypeTemp(derived.get()), copy });
            }
            else {
                setter.type->_from_json(setter.ptr, from, 0);
            }
        }
    }

private:
    std::deque<std::string> path;
    Json from;
    Json to;
};


bool IsValidInputChar(char c)
{
    return std::isdigit(c) || c == '.' || c == ',' || c == '-' || c == '+';
}

template<typename T>
bool TryAdd(T a, int64_t b, T& result) {
    static_assert(std::is_integral_v<T>, "T must be integral");

    if constexpr (std::is_unsigned_v<T>) {
        if (b >= 0) {
            auto ub = static_cast<std::make_unsigned_t<T>>(b);
            if (a > std::numeric_limits<T>::max() - ub) {
                return true;  // переполнение вверх
            }
            result = a + ub;
            return false;
        }
        else {
            auto ub = static_cast<std::make_unsigned_t<T>>(-b);
            if (a < ub) {
                return true;  // «underflow» (выход за нижнюю границу)
            }
            result = a - ub;
            return false;
        }
    }
    else {
        // знаковый тип
        if (b > 0) {
            if (a > std::numeric_limits<T>::max() - b) {
                return true;  // переполнение вверх
            }
        }
        else {
            // b ≤ 0
            if (a < std::numeric_limits<T>::min() - b) {
                return true;  // переполнение вниз
            }
        }
        result = a + static_cast<T>(b);
        return false;
    }
}

// SafeAdd: сначала пробуем сложить, если переполнение — возвращаем границу,
// иначе обрезаем результат по [min, max].
template<typename T>
static T SafeAdd(T value, int64_t delta, T min, T max) {
    T sum;
    if (TryAdd(value, delta, sum)) {
        // при переполнении выбираем верхнюю или нижнюю границу
        return delta > 0 ? max : min;
    }
    if (sum > max) return max;
    if (sum < min) return min;
    return sum;
}



bool LabelTextUniversal(const char* label, const char* str_id, float* delta, std::function<void()> onStartEdit = 0, std::function<void()> onEndEdit = 0) {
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
        if (onEndEdit) onEndEdit();
        *delta = 0;
        return true;
    }

    if (ImGui::IsItemClicked(ImGuiMouseButton_Left)) {
        auto& io = ImGui::GetIO();
        mPos = MouseModule::GetMouseWindowPos();
        if (onStartEdit) onStartEdit();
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
    static Json before;
    static bool edited{ false };
    static bool finished{ false };

    auto onStart = [&]() {
        before = Typer::Get<float>()._to_json(value, 0);
        edited = false;
        };
    auto onEnd = [&]() {
        finished = true;
        };

    float delta;
    if (LabelTextUniversal(label, str_id, &delta, onStart, onEnd)) {
        delta *= std::abs(delta) * step;
        edited |= delta != 0;
        *value = std::clamp(*value + delta, min, max);

        if (finished) {
            if (edited)
            {
                CommandHistory::ExecuteCommand(std::make_unique<InspectorEditCommand>(ImGuiHistory::path._Get_container(), before, Typer::Get<float>()._to_json(value, 0)));
            }
            edited = false;
            finished = false;
        }

        return true;
    }
    return false;
}

bool ImGui::LabelTextEx(const char* label, const char* str_id, double* value, double step, double min, double max)
{
    static Json before;
    static bool edited{ false };
    static bool finished{ false };

    auto onStart = [&]() {
        before = Typer::Get<float>()._to_json(value, 0);
        edited = false;
        };
    auto onEnd = [&]() {
        finished = true;
        };

    float delta;
    if (LabelTextUniversal(label, str_id, &delta, onStart, onEnd)) {
        delta *= std::abs(delta) * step;
        edited |= delta != 0;
        *value = std::clamp(*value + (double)delta, min, max);

        if (finished) {
            if (edited)
            {
                CommandHistory::ExecuteCommand(std::make_unique<InspectorEditCommand>(ImGuiHistory::path._Get_container(), before, Typer::Get<float>()._to_json(value, 0)));
            }
            edited = false;
            finished = false;
        }

        return true;
    }
    return false;
}


#define LABELTEXTEX(_type) \
bool ImGui::LabelTextEx(const char* label, const char* str_id, _type* value, _type step, _type min, _type max) { \
    static Json before; \
    static bool edited{ false }; \
    static bool finished{ false }; \
    auto onStart = [&]() { \
        before = Typer::Get<_type>()._to_json(value, 0); \
        edited = false; \
        }; \
    auto onEnd = [&]() { \
        finished = true; \
        }; \
    float delta; \
    if (LabelTextUniversal(label, str_id, &delta, onStart, onEnd)) { \
        delta *= step; \
        edited |= (int64_t)delta != 0; \
        *value = SafeAdd(*value, (int64_t)delta, min, max); \
        if (finished) { \
            if (edited) \
            { \
                CommandHistory::ExecuteCommand(std::make_unique<InspectorEditCommand>(ImGuiHistory::path._Get_container(), before, Typer::Get<_type>()._to_json(value, 0))); \
            } \
            edited = false; \
            finished = false; \
        } \
        return true; \
    } \
    return false; \
} \

LABELTEXTEX(int8_t)
LABELTEXTEX(int16_t)
LABELTEXTEX(int32_t)
LABELTEXTEX(int64_t)

LABELTEXTEX(uint8_t)
LABELTEXTEX(uint16_t)
LABELTEXTEX(uint32_t)
LABELTEXTEX(uint64_t)





bool ImGui::InputFieldEx(const char* str_id, float* value, float min, float max)
{
    static bool firstEdit{ false };
    static Json before;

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

    bool retVal = ImGui::InputText(std::format("##InputFieldEx{}", str_id).c_str(), &buf, ImGuiInputTextFlags_CharsDecimal | ImGuiInputTextFlags_AutoSelectAll | ImGuiInputTextFlags_CallbackEdit);
    if (retVal && !firstEdit)
    {
        firstEdit = true;
        before = Typer::Get<float>()._to_json(value, 0);
    }
    if (ImGui::IsItemDeactivatedAfterEdit() && firstEdit)
    {
        firstEdit = false;

        if (!ImGui::IsKeyPressed(ImGuiKey_Escape))
        {
            try {
                *value = std::clamp(std::stof(buf), min, max);
            }
            catch (...) {}

            CommandHistory::ExecuteCommand(std::make_unique<InspectorEditCommand>(ImGuiHistory::path._Get_container(), before, Typer::Get<float>()._to_json(value, 0)));
        }
        return true;
    }
    return false;
}

bool ImGui::InputFieldEx(const char* str_id, double* value, double min, double max)
{
    static bool firstEdit{ false };
    static Json before;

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

    bool retVal = ImGui::InputText(std::format("##InputFieldEx{}", str_id).c_str(), &buf, ImGuiInputTextFlags_CharsDecimal | ImGuiInputTextFlags_AutoSelectAll | ImGuiInputTextFlags_CallbackEdit);
    if (retVal && !firstEdit)
    {
        firstEdit = true;
        before = Typer::Get<double>()._to_json(value, 0);
    }
    if (ImGui::IsItemDeactivatedAfterEdit() && firstEdit)
    {
        firstEdit = false;

        if (!ImGui::IsKeyPressed(ImGuiKey_Escape))
        {
            try {
                *value = std::clamp(std::stod(buf), min, max);
            }
            catch (...) {}

            CommandHistory::ExecuteCommand(std::make_unique<InspectorEditCommand>(ImGuiHistory::path._Get_container(), before, Typer::Get<double>()._to_json(value, 0)));
        }
        return true;
    }
    return false;
}

#define INPUTFIELDEX(_type, _conv) \
bool ImGui::InputFieldEx(const char* str_id, _type* value, _type min, _type max) { \
static bool firstEdit{ false }; \
static Json before; \
std::string buf{ std::to_string(*value) }; \
bool retVal =ImGui::InputText(std::format("##InputFieldEx{}", str_id).c_str(), &buf, ImGuiInputTextFlags_CharsDecimal | ImGuiInputTextFlags_AutoSelectAll); \
if (retVal && !firstEdit) \
{ \
    firstEdit = true; \
    before = Typer::Get<_type>()._to_json(value, 0); \
} \
if (ImGui::IsItemDeactivatedAfterEdit() && firstEdit) \
{ \
    firstEdit = false; \
    if (!ImGui::IsKeyPressed(ImGuiKey_Escape)) \
    { \
        try { \
            *value = std::clamp((_type)std::_conv(buf), (_type)min, (_type)max); \
        } \
        catch (...) {} \
        CommandHistory::ExecuteCommand(std::make_unique<InspectorEditCommand>(ImGuiHistory::path._Get_container(), before, Typer::Get<_type>()._to_json(value, 0))); \
    } \
    return true; \
} \
return false; \
}

INPUTFIELDEX(int8_t, stoi)
INPUTFIELDEX(int16_t, stoi)
INPUTFIELDEX(int32_t, stoi)
INPUTFIELDEX(int64_t, stoll)

INPUTFIELDEX(uint8_t, stoul)
INPUTFIELDEX(uint16_t, stoul)
INPUTFIELDEX(uint32_t, stoul)
INPUTFIELDEX(uint64_t, stoull)



















// with Type









bool ImGui::LabelTextEx(const char* label, const char* str_id, Type& val, size_t id, float step, float min, float max)
{
    float delta;
    void* ptr = (void*)id;
    static Json before;
    static bool edited{ false };
    static bool finished{ false };

    auto onStart = [&]() {
        before = val.ToJson();
        edited = false;
        };
    auto onEnd = [&]() {
        finished = true;
        };

    if (LabelTextUniversal(label, str_id, &delta, onStart, onEnd)) {
        delta *= std::abs(delta) * step;
        edited |= delta != 0;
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

        if (finished) {
            if (edited)
            {
                CommandHistory::ExecuteCommand(std::make_unique<InspectorEditCommand>(ImGuiHistory::path._Get_container(), before, val.ToJson()));
            }
            edited = false;
            finished = false;
        }

        return true;
    }
    return false;
}

bool ImGui::LabelTextEx(const char* label, const char* str_id, Type& val, size_t id, double step, double min, double max)
{
    float delta;
    void* ptr = (void*)id;
    static Json before;
    static bool edited{ false };
    static bool finished{ false };

    auto onStart = [&]() {
        before = val.ToJson();
        edited = false;
        };
    auto onEnd = [&]() {
        finished = true;
        };

    if (LabelTextUniversal(label, str_id, &delta, onStart, onEnd)) {
        delta *= std::abs(delta) * step;
        edited |= delta != 0;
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

        if (finished) {
            if (edited)
            {
                CommandHistory::ExecuteCommand(std::make_unique<InspectorEditCommand>(ImGuiHistory::path._Get_container(), before, val.ToJson()));
            }
            edited = false;
            finished = false;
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

int OnEdit(ImGuiInputTextCallbackData* data) {
    Logger::LogInfo("Hello");
    return 0;
}


bool ImGui::InputFieldExF(const char* str_id, Type& val, size_t id, float min, float max)
{
    float value;
    void* ptr = (void*)id;
    static bool firstEdit{ false };
    static Json before;

    if (val._getter) {
        value = val._getter->Apply({ Type::GetType(ptr) }).Get<float>();
    }
    else {
        value = val.Get<float>();
    }

    std::string buf = std::to_string(value);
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

    bool retVal = ImGui::InputText(std::format("##InputFieldEx{}", str_id).c_str(), &buf, ImGuiInputTextFlags_CharsDecimal | ImGuiInputTextFlags_AutoSelectAll);
    if (retVal && !firstEdit) 
    {
        firstEdit = true;
        before = val.ToJson();
    }
    
    if (ImGui::IsItemDeactivatedAfterEdit() && firstEdit)
    {
        firstEdit = false;

        if (!ImGui::IsKeyPressed(ImGuiKey_Escape))
        {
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

            CommandHistory::ExecuteCommand(std::make_unique<InspectorEditCommand>(ImGuiHistory::path._Get_container(), before, val.ToJson()));
        }

        return true;
    }

    return false;
}

bool ImGui::InputFieldExD(const char* str_id, Type& val, size_t id, double min, double max)
{
    double value;
    void* ptr = (void*)id;
    static bool firstEdit{ false };
    static Json before;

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

    bool retVal = ImGui::InputText(std::format("##InputFieldEx{}", str_id).c_str(), &buf, ImGuiInputTextFlags_CharsDecimal | ImGuiInputTextFlags_AutoSelectAll);
    if (retVal && !firstEdit)
    {
        firstEdit = true;
        before = val.ToJson();
    }

    if (ImGui::IsItemDeactivatedAfterEdit() && firstEdit)
    {
        firstEdit = false;

        if (!ImGui::IsKeyPressed(ImGuiKey_Escape))
        {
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

            CommandHistory::ExecuteCommand(std::make_unique<InspectorEditCommand>(ImGuiHistory::path._Get_container(), before, val.ToJson()));
        }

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
    double prev;
    bool edited{ false };

    if (var.type->size_in_bytes == 4) {
        prev = var.Get<float>();
    }
    else {
        prev = var.Get<double>();
    }
    
    if (var.type->size_in_bytes == 4) {
        edited |= ImGui::LabelTextEx(name.c_str(), std::format("##{}", id).c_str(), var, id, 0.01f);
    }
    else {
        edited |= ImGui::LabelTextEx(name.c_str(), std::format("##{}", id).c_str(), var, id, 0.01);
    }

    ImGui::TableSetColumnIndex(1);
    if (var.type->size_in_bytes == 4) {
        edited |= ImGui::InputFieldExF(std::format("##{}{}", name, id).c_str(), var, id);
    }
    else {
        edited |= ImGui::InputFieldExD(std::format("##{}{}", name, id).c_str(), var, id);
    }

    if (edited) {
        double next;
        if (var.type->size_in_bytes == 4) {
            next = var.Get<float>();
        }
        else {
            next = var.Get<double>();
        }
        //Logger::LogWarn("Edited: {} from {} to {}", ImGuiHistory::path, prev, next);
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
    var.Iterate([&i, &id](Type t) 
        {
            ImGuiHistory::path.push(std::to_string(i));
            ImGui::DrawTypeVariable(std::to_string(i++), t, id);
            ImGuiHistory::path.pop();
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
            ImGuiHistory::path.push(p.name);
            DrawTypeVariable(p.name, t, (size_t)objPtr);
            ImGuiHistory::path.pop();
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

void ImGuiHistory::BeforeEdit(Type& var)
{
    Json data = var.ToJson();
    std::stringstream ss;
    ss << data;
    Logger::LogWarn("BeforeEdit: {} from {}", ImGuiHistory::path, ss.str());
}

void ImGuiHistory::AfterEdit(Type& var)
{
    Json data = var.ToJson();
    std::stringstream ss;
    ss << data;
    Logger::LogWarn("AfterEdit: {} to {}", ImGuiHistory::path, ss.str());
}

std::stack<std::string> ImGuiHistory::path;
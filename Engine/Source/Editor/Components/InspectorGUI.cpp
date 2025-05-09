#include <Editor/Components/InspectorGUI.hpp>
#include <Engine/Serialization/Object.hpp>
#include <Editor/Components/Hierarchy.hpp>
#include <Engine/Core/GameObject.hpp>
#include <ImGUI/ImGUI.hpp>
//#include <SFML/Window.hpp>
#include <Engine/Window/Window.hpp>

void InspectorGUI::Awake()
{
	//IsActive = false;
}



void DrawTypeVariable(std::string const& name, Type& var, size_t id);

bool FindIgnoreCase(std::string a, std::string b) {
    std::transform(a.begin(), a.end(), a.begin(), [](unsigned char c) { return std::tolower(c); });
    std::transform(b.begin(), b.end(), b.begin(), [](unsigned char c) { return std::tolower(c); });
    return a.find(b) != std::string::npos;
}

void DrawNull(const std::string& name) {
    ImGui::TableNextRow();
    ImGui::TableSetColumnIndex(0);
    ImGui::TextUnformatted(name.c_str());
    ImGui::TableSetColumnIndex(1);
    ImGui::TextUnformatted("Null");
}

void DrawIntegral(const std::string& name, Type& var, size_t id) {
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

void DrawFloat(const std::string& name, Type& var, size_t id) {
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

void DrawBool(const std::string& name, Type& var, size_t id) {
    ImGui::TableNextRow();
    ImGui::TableSetColumnIndex(0);
    ImGui::TextUnformatted(name.c_str());
    ImGui::TableSetColumnIndex(1);
    ImGui::Checkbox(std::format("##{}{}", name, id).c_str(), &var.Get<bool>());
}

void DrawPair(const std::string& name, Type& var, size_t id) {
    ImGui::TableNextRow(); ImGui::TableSetColumnIndex(0);
    ImGui::TextUnformatted(name.c_str());
    ImGui::TableSetColumnIndex(1);
    ImGui::TextUnformatted("Pair");
}

void DrawRawPointer(const std::string& name, Type& var, size_t id) {
    ImGui::TableNextRow(); ImGui::TableSetColumnIndex(0);
    ImGui::TextUnformatted(name.c_str());
    ImGui::TableSetColumnIndex(1);
    ImGui::TextUnformatted("RawPointer");
}

void DrawSmartPointer(const std::string& name, Type& var, size_t id) {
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

void DrawEnum(const std::string& name, Type& var, size_t id) {
    ImGui::TableNextRow(); ImGui::TableSetColumnIndex(0);
    ImGui::TextUnformatted(name.c_str());
    ImGui::TableSetColumnIndex(1);
    ImGui::TextUnformatted("Enum");
}

void DrawChar(const std::string& name, Type& var, size_t id) {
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

void DrawString(const std::string& name, Type& var, size_t id) {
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

void DrawIterableSimple(const std::string& name, Type& var, size_t id) {
    ImGui::TableNextRow(); ImGui::TableSetColumnIndex(0);
    ImGui::TextUnformatted(name.c_str());
    ImGui::TableSetColumnIndex(1);
    // упрощённый рендеринг для iterable
    ImGui::TextUnformatted("[Iterable]");
    ImGui::Indent();
    // можно добавить логику элементов здесь
    ImGui::Unindent();
    ImGui::Separator();
}

void DrawIterablePair(const std::string& name, Type& var, size_t id) {
    ImGui::TableNextRow(); ImGui::TableSetColumnIndex(0);
    ImGui::TextUnformatted(name.c_str());
    ImGui::TableSetColumnIndex(1);
    // упрощённый рендеринг пары
    ImGui::TextUnformatted("[IterablePair]");
    ImGui::Unindent();
    ImGui::Separator();
}

void DrawObject(const std::string& name, Type& var, size_t id) {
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

void DrawFunctions(const std::string& name, Function f) {
    ImGui::TableNextRow(); ImGui::TableSetColumnIndex(0);
    ImGui::TextUnformatted(name.c_str());
    ImGui::TableSetColumnIndex(1);
    ImGui::TextUnformatted("No data");
}

void DrawTypeVariable(const std::string& name, Type& var, size_t id) {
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
//void DrawNull(std::string const& name) {
//    ImGui::Text(name.c_str());
//    ImGui::NextColumn();
//    ImGui::Text("Null");
//    ImGui::NextColumn();
//}
//
///*
//var.constant_;
//var.unsigned_;
//var.sizeof_;
//*/
//void DrawIntegral(std::string const& name, Type& var, size_t id) {
//    if (var.type->is_unsigned) {
//        // unsigned
//        switch (var.type->size_in_bytes)
//        {
//        case 1:
//            ImGui::LabelTextEx(name.c_str(), std::format("##{}", id).c_str(), &var.Get<uint8_t>());
//            ImGui::NextColumn();
//            ImGui::InputFieldEx(std::format("##{}{}", name, id).c_str(), &var.Get<uint8_t>());
//            ImGui::NextColumn();
//            return;
//        case 2:
//            ImGui::LabelTextEx(name.c_str(), std::format("##{}", id).c_str(), &var.Get<uint16_t>());
//            ImGui::NextColumn();
//            ImGui::InputFieldEx(std::format("##{}{}", name, id).c_str(), &var.Get<uint16_t>());
//            ImGui::NextColumn();
//            return;
//        case 4:
//            ImGui::LabelTextEx(name.c_str(), std::format("##{}", id).c_str(), &var.Get<uint32_t>());
//            ImGui::NextColumn();
//            ImGui::InputFieldEx(std::format("##{}{}", name, id).c_str(), &var.Get<uint32_t>());
//            ImGui::NextColumn();
//            return;
//        case 8:
//            ImGui::LabelTextEx(name.c_str(), std::format("##{}", id).c_str(), &var.Get<uint64_t>());
//            ImGui::NextColumn();
//            ImGui::InputFieldEx(std::format("##{}{}", name, id).c_str(), &var.Get<uint64_t>());
//            ImGui::NextColumn();
//            return;
//        }
//    }
//    // signed
//    switch (var.type->size_in_bytes)
//    {
//    case 1:
//        ImGui::LabelTextEx(name.c_str(), std::format("##{}", id).c_str(), &var.Get<int8_t>());
//        ImGui::NextColumn();
//        ImGui::InputFieldEx(std::format("##{}{}", name, id).c_str(), &var.Get<int8_t>());
//        ImGui::NextColumn();
//        return;
//    case 2:
//        ImGui::LabelTextEx(name.c_str(), std::format("##{}", id).c_str(), &var.Get<int16_t>());
//        ImGui::NextColumn();
//        ImGui::InputFieldEx(std::format("##{}{}", name, id).c_str(), &var.Get<int16_t>());
//        ImGui::NextColumn();
//        return;
//    case 4:
//        ImGui::LabelTextEx(name.c_str(), std::format("##{}", id).c_str(), &var.Get<int32_t>());
//        ImGui::NextColumn();
//        ImGui::InputFieldEx(std::format("##{}{}", name, id).c_str(), &var.Get<int32_t>());
//        ImGui::NextColumn();
//        return;
//    case 8:
//        ImGui::LabelTextEx(name.c_str(), std::format("##{}", id).c_str(), &var.Get<int64_t>());
//        ImGui::NextColumn();
//        ImGui::InputFieldEx(std::format("##{}{}", name, id).c_str(), &var.Get<int64_t>());
//        ImGui::NextColumn();
//        return;
//    }
//}
//
///*
//var.constant_;
//var.sizeof_;
//*/
//void DrawFloat(std::string const& name, Type& var, size_t id) {
//    
//    if (var.type->size_in_bytes == 4) {
//        ImGui::LabelTextEx(name.c_str(), std::format("##{}", id).c_str(), var, id, 0.01f);
//        ImGui::NextColumn();
//        ImGui::InputFieldExF(std::format("##{}{}", name, id).c_str(), var, id);
//        ImGui::NextColumn();
//    }
//    else {
//        ImGui::LabelTextEx(name.c_str(), std::format("##{}", id).c_str(), var, id, 0.01);
//        ImGui::NextColumn();
//        ImGui::InputFieldExD(std::format("##{}{}", name, id).c_str(), var, id);
//        ImGui::NextColumn();
//    }
//}
//
///*
//var.constant_;
//*/
//void DrawBool(std::string const& name, Type& var, size_t id) {
//    ImGui::Text(name.c_str());
//    ImGui::NextColumn();
//    ImGui::Checkbox(std::format("##{}{}", name, id).c_str(), &var.Get<bool>());
//    ImGui::NextColumn();
//}
//
///*
//var.constant_;
//*/
//void DrawPair(std::string const& name, Type& var, size_t id) {
//    ImGui::Text(name.c_str());
//    ImGui::NextColumn();
//    ImGui::Text("Pair");
//    ImGui::NextColumn();
//}
//
//void DrawRawPointer(std::string const& name, Type& var, size_t id) {
//    ImGui::Text(name.c_str());
//    ImGui::NextColumn();
//    ImGui::Text("RawPointer");
//    ImGui::NextColumn();
//}
//
//void DrawSmartPointer(std::string const& name, Type& var, size_t id) {
//    ImGui::Text(name.c_str());
//    ImGui::NextColumn();
//
//    auto ci = StaticClassInfo::GetInfo(var.type->pointer_type_id);
//    if (ci && ci->inspectorViewPtr) {
//        ci->inspectorViewPtr(var, name, id);
//    }
//    else {
//        ImGui::Button(std::format("[{}]##{}", var.type->pointer_type_name, var.GetAddress()).c_str());
//        ImGui::NextColumn();
//    }
//}
//
//void DrawEnum(std::string const& name, Type& var, size_t id) {
//    ImGui::Text(name.c_str());
//    ImGui::NextColumn();
//    ImGui::Text("Enum");
//    ImGui::NextColumn();
//}
//
//void DrawChar(std::string const& name, Type& var, size_t id) {
//    ImGui::Text(name.c_str());
//    ImGui::NextColumn();
//    ImGui::PushItemWidth(ImGui::GetFrameHeight());
//    switch (var.type->char_type)
//    {
//    case concepts::CharType::ansi:
//    {
//        std::string buf; buf += var.Get<char>();
//        if(ImGui::InputText(std::format("##{}{}", name, id).c_str(), &buf, ImGuiInputTextFlags_EnterReturnsTrue)){
//            if (buf.empty()) return;
//            var.Get<char>() = buf[0];
//        }
//        ImGui::NextColumn();
//        return;
//    }
//    }
//    ImGui::Text("unsupported char type");
//    ImGui::NextColumn();
//}
//
//#include <Engine/Debug/Logger.hpp>
//
//void DrawString(std::string const& name, Type& var, size_t id) {
//    ImGui::Text(name.c_str());
//    ImGui::NextColumn();
//    
//    switch (var.type->string_type)
//    {
//    case concepts::CharType::ansi:
//        if (ImGui::InputText(std::format("##{}{}", name, id).c_str(), &var.Get<std::string>())) {
//            //std::cout << var.Get<std::string>() << '\n';
//        }
//        ImGui::NextColumn();
//        return;
//    }
//    ImGui::Text("unsupported string type");
//    ImGui::NextColumn();
//}
//
//void DrawIterableSimple(std::string const& name, Type& var, size_t id) {
//    ImGui::Text(name.c_str());
//    ImGui::NextColumn();
//    ImGui::NextColumn();
//    ImGui::Indent();
//    size_t i = 0;
//    //for (Type piece : var) {
//    //    DrawTypeVariable(std::to_string(i), piece, id);
//    //    i++;
//    //}
//    if (ImGui::Button("Add")) {
//    }
//    ImGui::Unindent();
//    ImGui::Separator();
//}
//
//void DrawIterablePair(std::string const& name, Type& var, size_t id) {
//    ImGui::Text(name.c_str());
//    ImGui::NextColumn();
//    ImGui::NextColumn();
//    ImGui::Indent();
//    //for (Type piece : var) {
//    //    std::stringstream ss;
//    //    ss << piece.first().ToJson();
//    //    DrawTypeVariable(ss.str(), piece.second(), id);
//    //}
//    ImGui::Unindent();
//    ImGui::Separator();
//}
//
//void DrawObject(std::string const& name, Type& var, size_t id) {
//    ImGui::Text(name.c_str());
//    ImGui::NextColumn();
//
//    void* obj = var.ptr;
//    auto ci = StaticClassInfo::GetInfo(var.type->hash_code);
//    if (ci->inspectorView) {
//        ci->inspectorView(var, name, id);
//    }
//    else {
//        ImGui::Indent();
//        ImGui::NextColumn();
//
//        for (auto& p : ci->properties) {
//            Type t = p.GetType(obj);
//            DrawTypeVariable(p.name, t, (size_t)obj);
//        }
//        ImGui::Unindent();
//        ImGui::Separator();
//    }
//}
//
//void DrawTypeVariable(std::string const& name, Type& var, size_t id) {
//
//    if (var.type->is_bool) { DrawBool(name, var, id); }
//    else if (var.type->char_type != concepts::CharType::none) { DrawChar(name, var, id); }
//    else if (var.type->is_integral) { DrawIntegral(name, var, id); }
//    else if (var.type->is_floating_point) { DrawFloat(name, var, id); }
//    else if (var.type->is_pair) { DrawPair(name, var, id); }
//    else if (var.type->is_raw_pointer) { DrawRawPointer(name, var, id); }
//    else if (var.type->is_smart_pointer) { DrawSmartPointer(name, var, id); }
//    else if (var.type->is_enum) { DrawEnum(name, var, id); }
//    else if (StaticClassInfo::HasType(var.type->hash_code)) { DrawObject(name, var, id); }
//    else if (var.type->string_type != concepts::CharType::none) { DrawString(name, var, id); }
//    else if (var.type->has_begin_end) {
//        if (!var.type->returns_pair) { DrawIterableSimple(name, var, id); }
//        DrawIterablePair(name, var, id);
//    }
//    else {
//        ImGui::Text(name.c_str());
//        ImGui::NextColumn();
//        ImGui::Text(var.type->type_name.c_str());
//        ImGui::NextColumn();
//    }
//}
//
//void DrawFunctions(std::string const& name, Function f) {
//    ImGui::Text(name.c_str());
//    ImGui::NextColumn();
//    ImGui::Text("No data");
//    ImGui::NextColumn();
//}

size_t CountFunctions(std::shared_ptr<StaticClassInfo> sci) {
    size_t cnt{ sci->methods.size() };
    for (auto& b : sci->bases) {
        cnt += CountFunctions(b);
    }
    return cnt;
}

void RecursiveVisitClassInfo(std::shared_ptr<void> ptr, std::shared_ptr<StaticClassInfo> root, std::function<void(std::shared_ptr<void> ptr, std::shared_ptr<StaticClassInfo>)> func) {
    for (auto& u : root->bases) {
        RecursiveVisitClassInfo(root->casts[u->hash_code](ptr), u, func);
    }
    func(ptr, root);
}

#include <Editor/VisualStudio/VisualStudio.hpp>
#include <Engine/FileManager/FileManager.hpp>

void InspectorGUI::OnGUI()
{
    static bool dragging{ false };
    if (ImGui::Begin("Inspector")) {

        if (!Hierarchy::selectedObject.expired()) {
            auto obj = Hierarchy::selectedObject.lock();

            // Редактирование имени объекта
            std::string objName{ obj->GetName() };
            if (ImGui::InputText("###ObjectName", &objName))
            {
                obj->SetName(objName);
            }
            {
                ImGui::SameLine();
                bool objActive = obj->GetActive();
                if (ImGui::Checkbox("##ObjectToggle", &objActive)) {
                    obj->SetActive(objActive);
                }
            }
            ImGui::NewLine();

            // Отображение компонентов в столбик
            for (auto& val : obj->GetComponentsSorted()) {

                bool alive = true;
                auto sci = StaticClassInfo::GetInfo(val.hash); 
                
                std::shared_ptr<void> orig_ptr = sci->cast_to_derived_from_component(val.component);
                auto typeName = sci->name;
                auto file = sci->file;
                ImGui::PushID(typeName.c_str());

                std::string headerLabel = typeName + "###" + std::to_string(val.hash) + val.component->GetUUID();

                // Заголовок компонента с кнопкой троеточия
                if (ImGui::CollapsingHeader(headerLabel.c_str(), &alive, ImGuiTreeNodeFlags_DefaultOpen)) {
                    // isActive
                    if (typeName != "Transform") {
                        ImGui::SameLine();
                        bool objActive = val.component->GetActive();
                        if (ImGui::Checkbox(std::format("##isActive{}", val.component->GetUUID()).c_str(), &objActive)) {
                            val.component->SetActive(objActive);
                        }
                    }
                    ImGui::SameLine();
                    // GoToFile
                    if (ImGui::Button(std::format("GoToFile##GoToFile{}", val.component->GetUUID()).c_str())) {
                        auto proj = VisualStudio::AnyOpenProject(fs::current_path());
                        if (proj) {
                            proj->Activate();
                            proj->OpenItem(file);
                        }
                        //system(std::format("start {}", val.component->GetStaticClassInfo()->file).c_str());
                    }

                    //ImGui::Columns(2, "VariableTable");
                    if (ImGui::BeginTable("VariableTable", 2,
                        ImGuiTableFlags_BordersInnerV     // разделители между столбцами
                        //| ImGuiTableFlags_Resizable         // чтобы можно было ресайзить
                    /*| другие флаги по желанию */))
                    {
                        // настраиваем колонки
                        ImGui::TableSetupColumn("Names", ImGuiTableColumnFlags_WidthFixed | ImGuiTableColumnFlags_NoResize, /*ширина=*/0.0f);
                        ImGui::TableSetupColumn("Values", ImGuiTableColumnFlags_WidthStretch | ImGuiTableColumnFlags_NoResize);
                        //ImGui::TableHeadersRow(); // (если не нужна строка заголовков — можно убрать)

                        // Отображение свойств компонента

                        if (sci->inspectorViewComponent) {
                            sci->inspectorViewComponent(val.component.get(), obj->GetName(), (size_t)(obj.get()));
                        }
                        else {
                            RecursiveVisitClassInfo(orig_ptr, sci, [](std::shared_ptr<void> loc_ptr, std::shared_ptr<StaticClassInfo> ci)
                                {
                                    for (auto& p : ci->properties) {

                                        Type t = p.GetType(loc_ptr.get());
                                        DrawTypeVariable(p.name, t, (size_t)(loc_ptr.get()));
                                    }
                                });
                        }

                        //ImGui::Columns(1); // Возвращаемся к одному столбцу
                        ImGui::EndTable();
                    }
                }
                ImGui::PopID();
                if (!alive && typeName != "Transform") {
                    obj->DeleteComponent(val.hash);
                    break;
                }
            }

            ImGui::NewLine();

            // Выпадающий список для добавления нового компонента
            static std::string searchQuery{"0921834761Wdxkcksj#!~CXClvroiskc"}; // Переменная для хранения поискового запроса
            static std::string currentSearchQuery;
            static std::map<std::string, size_t> list;

            if (ImGui::Button("Add Component")) {
                ImGui::OpenPopup("AddComponentPopup");
            }

            if (ImGui::BeginPopup("AddComponentPopup")) {
                // Поисковая строка
                ImGui::InputText("Search", &currentSearchQuery);

                if (currentSearchQuery != searchQuery) {
                    searchQuery = currentSearchQuery;

                    list.clear();

                    // Список доступных компонентов
                    for (const auto& [key, value] : StaticClassInfo::GetTypeRegistry()) {
                        if (!value->is_component) continue;

                        // Фильтрация по поисковому запросу
                        if (searchQuery.empty() || FindIgnoreCase(value->name, searchQuery)) {
                            list[value->name] = key;
                        }
                    }
                }

                for (auto& [name, hash] : list) {
                    if (obj->HasComponent(hash)) continue;
                    if (ImGui::Selectable(name.c_str())) {
                        obj->AddComponent(hash);
                        searchQuery.clear(); // Очистить поиск после выбора
                        ImGui::CloseCurrentPopup();
                    }
                }

                // Список доступных компонентов
                //for (const auto& [key, value] : StaticClassInfo::GetTypeRegistry()) {
                //    if (value->is_component && !obj->HasComponent(key)) {
                //        // Фильтрация по поисковому запросу
                //        if (searchQuery.empty() || FindIgnoreCase(value->name, searchQuery)) {
                //            if (ImGui::Selectable(value->name.c_str())) {
                //                obj->AddComponent(key);
                //                searchQuery.clear(); // Очистить поиск после выбора
                //                ImGui::CloseCurrentPopup();
                //            }
                //        }
                //    }
                //}

                ImGui::EndPopup();
            }
        }
    }
    ImGui::End();
}

void InspectorGUI::OnDestroy()
{
}


/////////////////////////////////////////
    //if (ImGui::IsItemHovered())
    //{
    //    if (ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
    //        dragging = true;
    //    }
    //}
    //if (dragging) {
    //    ImVec2 windowPos = ImGui::GetWindowPos();
    //    ImVec2 windowSize = ImGui::GetWindowSize();
    //    ImVec2 delta = ImGui::GetIO().MouseDelta;
    //    ImGui::SetWindowPos(ImVec2(windowPos.x + delta.x, windowPos.y + delta.y));
    //}
    //if (ImGui::IsMouseReleased(ImGuiMouseButton_Left)) {
    //    dragging = false;
    //}
    /////////////////////////////////////////
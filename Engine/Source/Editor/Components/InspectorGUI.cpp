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

void DrawNull(std::string const& name) {
    ImGui::Text(name.c_str());
    ImGui::NextColumn();
    ImGui::Text("Null");
    ImGui::NextColumn();
}

/*
var.constant_;
var.unsigned_;
var.sizeof_;
*/
void DrawIntegral(std::string const& name, Type& var, size_t id) {
    if (var.type->is_unsigned) {
        // unsigned
        switch (var.type->size_in_bytes)
        {
        case 1:
            ImGui::LabelTextEx(name.c_str(), std::format("##{}", id).c_str(), &var.Get<uint8_t>());
            ImGui::NextColumn();
            ImGui::InputFieldEx(std::format("##{}{}", name, id).c_str(), &var.Get<uint8_t>());
            ImGui::NextColumn();
            return;
        case 2:
            ImGui::LabelTextEx(name.c_str(), std::format("##{}", id).c_str(), &var.Get<uint16_t>());
            ImGui::NextColumn();
            ImGui::InputFieldEx(std::format("##{}{}", name, id).c_str(), &var.Get<uint16_t>());
            ImGui::NextColumn();
            return;
        case 4:
            ImGui::LabelTextEx(name.c_str(), std::format("##{}", id).c_str(), &var.Get<uint32_t>());
            ImGui::NextColumn();
            ImGui::InputFieldEx(std::format("##{}{}", name, id).c_str(), &var.Get<uint32_t>());
            ImGui::NextColumn();
            return;
        case 8:
            ImGui::LabelTextEx(name.c_str(), std::format("##{}", id).c_str(), &var.Get<uint64_t>());
            ImGui::NextColumn();
            ImGui::InputFieldEx(std::format("##{}{}", name, id).c_str(), &var.Get<uint64_t>());
            ImGui::NextColumn();
            return;
        }
    }
    // signed
    switch (var.type->size_in_bytes)
    {
    case 1:
        ImGui::LabelTextEx(name.c_str(), std::format("##{}", id).c_str(), &var.Get<int8_t>());
        ImGui::NextColumn();
        ImGui::InputFieldEx(std::format("##{}{}", name, id).c_str(), &var.Get<int8_t>());
        ImGui::NextColumn();
        return;
    case 2:
        ImGui::LabelTextEx(name.c_str(), std::format("##{}", id).c_str(), &var.Get<int16_t>());
        ImGui::NextColumn();
        ImGui::InputFieldEx(std::format("##{}{}", name, id).c_str(), &var.Get<int16_t>());
        ImGui::NextColumn();
        return;
    case 4:
        ImGui::LabelTextEx(name.c_str(), std::format("##{}", id).c_str(), &var.Get<int32_t>());
        ImGui::NextColumn();
        ImGui::InputFieldEx(std::format("##{}{}", name, id).c_str(), &var.Get<int32_t>());
        ImGui::NextColumn();
        return;
    case 8:
        ImGui::LabelTextEx(name.c_str(), std::format("##{}", id).c_str(), &var.Get<int64_t>());
        ImGui::NextColumn();
        ImGui::InputFieldEx(std::format("##{}{}", name, id).c_str(), &var.Get<int64_t>());
        ImGui::NextColumn();
        return;
    }
}

/*
var.constant_;
var.sizeof_;
*/
void DrawFloat(std::string const& name, Type& var, size_t id) {
    
    if (var.type->size_in_bytes == 4) {
        ImGui::LabelTextEx(name.c_str(), std::format("##{}", id).c_str(), var, id, 0.01f);
        ImGui::NextColumn();
        ImGui::InputFieldExF(std::format("##{}{}", name, id).c_str(), var, id);
        ImGui::NextColumn();
    }
    else {
        ImGui::LabelTextEx(name.c_str(), std::format("##{}", id).c_str(), var, id, 0.01);
        ImGui::NextColumn();
        ImGui::InputFieldExD(std::format("##{}{}", name, id).c_str(), var, id);
        ImGui::NextColumn();
    }
}

/*
var.constant_;
*/
void DrawBool(std::string const& name, Type& var, size_t id) {
    ImGui::Text(name.c_str());
    ImGui::NextColumn();
    ImGui::Checkbox(std::format("##{}{}", name, id).c_str(), &var.Get<bool>());
    ImGui::NextColumn();
}

/*
var.constant_;
*/
void DrawPair(std::string const& name, Type& var, size_t id) {
    ImGui::Text(name.c_str());
    ImGui::NextColumn();
    ImGui::Text("Pair");
    ImGui::NextColumn();
}

void DrawRawPointer(std::string const& name, Type& var, size_t id) {
    ImGui::Text(name.c_str());
    ImGui::NextColumn();
    ImGui::Text("RawPointer");
    ImGui::NextColumn();
}

void DrawSmartPointer(std::string const& name, Type& var, size_t id) {
    ImGui::Text(name.c_str());
    ImGui::NextColumn();

    auto ci = StaticClassInfo::GetInfo(var.type->pointer_type_id);
    if (ci && ci->inspectorViewPtr) {
        ci->inspectorViewPtr(var, name, id);
    }
    else {
        ImGui::Button(std::format("[{}]##{}", var.type->pointer_type_name, var.GetAddress()).c_str());
        ImGui::NextColumn();
    }
}

void DrawEnum(std::string const& name, Type& var, size_t id) {
    ImGui::Text(name.c_str());
    ImGui::NextColumn();
    ImGui::Text("Enum");
    ImGui::NextColumn();
}

void DrawChar(std::string const& name, Type& var, size_t id) {
    ImGui::Text(name.c_str());
    ImGui::NextColumn();
    ImGui::PushItemWidth(ImGui::GetFrameHeight());
    switch (var.type->char_type)
    {
    case concepts::CharType::ansi:
    {
        std::string buf; buf += var.Get<char>();
        if(ImGui::InputText(std::format("##{}{}", name, id).c_str(), &buf, ImGuiInputTextFlags_EnterReturnsTrue)){
            if (buf.empty()) return;
            var.Get<char>() = buf[0];
        }
        ImGui::NextColumn();
        return;
    }
    }
    ImGui::Text("unsupported char type");
    ImGui::NextColumn();
}

#include <Engine/Debug/Logger.hpp>

void DrawString(std::string const& name, Type& var, size_t id) {
    ImGui::Text(name.c_str());
    ImGui::NextColumn();
    
    switch (var.type->string_type)
    {
    case concepts::CharType::ansi:
        if (ImGui::InputText(std::format("##{}{}", name, id).c_str(), &var.Get<std::string>())) {
            //std::cout << var.Get<std::string>() << '\n';
        }
        ImGui::NextColumn();
        return;
    }
    ImGui::Text("unsupported string type");
    ImGui::NextColumn();
}

void DrawIterableSimple(std::string const& name, Type& var, size_t id) {
    ImGui::Text(name.c_str());
    ImGui::NextColumn();
    ImGui::NextColumn();
    ImGui::Indent();
    size_t i = 0;
    //for (Type piece : var) {
    //    DrawTypeVariable(std::to_string(i), piece, id);
    //    i++;
    //}
    if (ImGui::Button("Add")) {
    }
    ImGui::Unindent();
    ImGui::Separator();
}

void DrawIterablePair(std::string const& name, Type& var, size_t id) {
    ImGui::Text(name.c_str());
    ImGui::NextColumn();
    ImGui::NextColumn();
    ImGui::Indent();
    //for (Type piece : var) {
    //    std::stringstream ss;
    //    ss << piece.first().ToJson();
    //    DrawTypeVariable(ss.str(), piece.second(), id);
    //}
    ImGui::Unindent();
    ImGui::Separator();
}

void DrawObject(std::string const& name, Type& var, size_t id) {
    ImGui::Text(name.c_str());
    ImGui::NextColumn();

    Object* obj = var.CastToObject();
    auto ci = StaticClassInfo::GetInfo(obj->GetHashCode());
    if (ci->inspectorView) {
        ci->inspectorView(var, name, id);
    }
    else {
        ImGui::Indent();
        ImGui::NextColumn();

        for (auto& p : ci->properties) {
            Type t = p.GetType(obj);
            DrawTypeVariable(p.name, t, (size_t)obj);
        }
        ImGui::Unindent();
        ImGui::Separator();
    }
}

void DrawTypeVariable(std::string const& name, Type& var, size_t id) {
    //Type var;
    //if (pd.type._setter) {
    //    if (pd.type._getter) {
    //        var = pd.type._getter->Apply();
    //    }
    //    else {
    //        var = _var.Copy();
    //    }
    //}
    //else {
    //    if (_var._getter) {
    //        var = _var._getter->Apply();
    //    }
    //    else {
    //        var = _var;
    //    }
    //}
    //if (var.type.is_none) { DrawNull(name); }
    if (var.type->is_bool) { DrawBool(name, var, id); }
    else if (var.type->char_type != concepts::CharType::none) { DrawChar(name, var, id); }
    else if (var.type->is_integral) { DrawIntegral(name, var, id); }
    else if (var.type->is_floating_point) { DrawFloat(name, var, id); }
    else if (var.type->is_pair) { DrawPair(name, var, id); }
    else if (var.type->is_raw_pointer) { DrawRawPointer(name, var, id); }
    else if (var.type->is_smart_pointer) { DrawSmartPointer(name, var, id); }
    else if (var.type->is_enum) { DrawEnum(name, var, id); }
    else if (var.type->is_castable_to_object) { DrawObject(name, var, id); }
    else if (var.type->string_type != concepts::CharType::none) { DrawString(name, var, id); }
    else if (var.type->has_begin_end) {
        if (!var.type->returns_pair) { DrawIterableSimple(name, var, id); }
        DrawIterablePair(name, var, id);
    }
    else {
        ImGui::Text(name.c_str());
        ImGui::NextColumn();
        ImGui::Text(var.type->type_name.c_str());
        ImGui::NextColumn();
    }

    //if (_var._setter) {
    //    _var._setter->Apply({ var });
    //}

    
}

void DrawFunctions(std::string const& name, Function f) {
    ImGui::Text(name.c_str());
    ImGui::NextColumn();
    ImGui::Text("No data");
    ImGui::NextColumn();
}

size_t CountFunctions(std::shared_ptr<StaticClassInfo> sci) {
    size_t cnt{ sci->methods.size() };
    for (auto& b : sci->bases) {
        cnt += CountFunctions(b.lock());
    }
    return cnt;
}

void RecursiveVisitClassInfo(std::shared_ptr<StaticClassInfo> root, std::function<void(std::shared_ptr<StaticClassInfo>)> func) {
    for (auto& u : root->bases) {
        RecursiveVisitClassInfo(u.lock(), func);
    }
    func(root);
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
                std::string headerLabel = val.component->GetTypeName() + "###" + std::to_string(val.hash) + val.component->GetUUID();

                // Заголовок компонента с кнопкой троеточия
                if (ImGui::CollapsingHeader(headerLabel.c_str(), &alive, ImGuiTreeNodeFlags_DefaultOpen)) {
                    // isActive
                    if (val.component->GetTypeName() != "Transform") {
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
                            proj->OpenItem(val.component->GetStaticClassInfo()->file);
                        }
                        //system(std::format("start {}", val.component->GetStaticClassInfo()->file).c_str());
                    }

                    ImGui::Columns(2, "VariableTable");

                    // Отображение свойств компонента
                    Object* obj = dynamic_cast<Object*>(val.component.get());
                    auto ci = val.component->GetStaticClassInfo();
                    if (ci->inspectorViewComponent) {
                        ci->inspectorViewComponent(val.component.get(), obj->GetTypeName(), (size_t)obj);
                    }
                    else {
                        RecursiveVisitClassInfo(val.component->GetStaticClassInfo(), [&obj](std::shared_ptr<StaticClassInfo> ci)
                            {
                                for (auto& p : ci->properties) {
                                    Type t = p.GetType(obj);
                                    DrawTypeVariable(p.name, t, (size_t)obj);
                                }

                                //for (auto& [name, type] : ci->methods) {
                                //    DrawTypeVariable(name, type(val.component.get()));
                                //}
                            });
                    }

                    //if (CountFunctions(val.component->GetStaticClassInfo()) != 0) {
                    //    ImGui::Columns(1); // Возвращаемся к одному столбцу
                    //    ImGui::NewLine();
                    //    ImGui::Text("Functions:");
                    //    ImGui::Separator();
                    //    ImGui::Columns(2, "VariableTable");
                    //
                    //    // functions
                    //    RecursiveVisitClassInfo(val.component->GetStaticClassInfo(), [&val](std::shared_ptr<StaticClassInfo> ci)
                    //        {
                    //            for (auto& [name, type] : ci->methods2) {
                    //                DrawFunctions(name, type(val.component.get()));
                    //            }
                    //        });
                    //}
                    // Завершаем таблицу
                    ImGui::Columns(1); // Возвращаемся к одному столбцу
                }
                if (!alive) {
                    obj->DeleteComponent(val.hash);
                    break;
                }
            }

            ImGui::NewLine();

            // Выпадающий список для добавления нового компонента
            static std::string searchQuery; // Переменная для хранения поискового запроса
            if (ImGui::Button("Add Component")) {
                ImGui::OpenPopup("AddComponentPopup");
            }

            if (ImGui::BeginPopup("AddComponentPopup")) {
                // Поисковая строка
                ImGui::InputText("Search", &searchQuery);

                // Список доступных компонентов
                for (const auto& [key, value] : StaticClassInfo::typeRegistry) {
                    if (value->isComponent && !obj->HasComponent(key)) {
                        // Фильтрация по поисковому запросу
                        if (searchQuery.empty() || FindIgnoreCase(value->name, searchQuery)) {
                            if (ImGui::Selectable(value->name.c_str())) {
                                obj->AddComponent(key);
                                searchQuery.clear(); // Очистить поиск после выбора
                                ImGui::CloseCurrentPopup();
                            }
                        }
                    }
                }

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
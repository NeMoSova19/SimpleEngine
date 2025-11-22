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

bool FindIgnoreCase(std::string a, std::string b) {
    std::transform(a.begin(), a.end(), a.begin(), [](unsigned char c) { return std::tolower(c); });
    std::transform(b.begin(), b.end(), b.begin(), [](unsigned char c) { return std::tolower(c); });
    return a.find(b) != std::string::npos;
}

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
#include <Engine/Core/Transform2D.hpp>
#include <Engine/Core/Transform3D.hpp>
#include <Engine/Events/MouseModule.hpp>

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
            {
                ImGui::SameLine();
                
                static const char* materialNames[] = 
                {
                    "None",
                    "Opaque",
                    "AlphaTested",
                    "Skybox",
                    "Transparent",
                    "Additive",
                    "Volumetric"
                };

                int currentMaterial = (int)obj->materialType; // индекс выбранного элемента

                //ImGui::Text("Тип материала:");
                //ImGui::SameLine();

                // --- Комбо-бокс ---
                if (ImGui::BeginCombo("##MaterialType", materialNames[currentMaterial]))
                {
                    for (int n = 0; n < IM_ARRAYSIZE(materialNames); n++)
                    {
                        bool isSelected = (currentMaterial == n);
                        if (ImGui::Selectable(materialNames[n], isSelected))
                        {
                            obj->materialType = (Material::Type)n;
                        }

                        // Подсветка текущего выбранного
                        if (isSelected)
                            ImGui::SetItemDefaultFocus();
                    }
                    ImGui::EndCombo();
                }

            }
            ImGui::NewLine();

            { // ITransform
                bool alive = true;
                auto& transform = obj->transform;
                auto iptr = transform.get();

                std::shared_ptr<StaticClassInfo> sci;
                std::shared_ptr<void> orig_ptr;
                bool is2d = true;

                if (Transform2D* ptr2d = dynamic_cast<Transform2D*>(iptr)) {
                    sci = StaticClassInfo::GetInfo<Transform2D>();
                    orig_ptr = std::shared_ptr<void>(ptr2d, [](void*) {});
                }
                
                else if (Transform3D* ptr3d = dynamic_cast<Transform3D*>(iptr)) {
                    is2d = false;
                    sci = StaticClassInfo::GetInfo<Transform3D>();
                    orig_ptr = std::shared_ptr<void>(ptr3d, [](void*) {});
                }

                std::string uuid = iptr->GetUUID();
                auto isActive = iptr->GetActive();
                auto hash = sci->hash_code;
                auto typeName = sci->name;
                auto file = sci->file;
                ImGui::PushID(typeName.c_str());

                std::string headerLabel = typeName + "###" + std::to_string(hash) + uuid;

                // Заголовок компонента с кнопкой троеточия
                if (ImGui::CollapsingHeader(headerLabel.c_str(), &alive, ImGuiTreeNodeFlags_DefaultOpen)) {

                    ImGui::SameLine();
                    // GoToFile
                    if (ImGui::Button(std::format("GoToFile##GoToFile{}", uuid).c_str())) {
                        auto proj = VisualStudio::AnyOpenProject(fs::current_path());
                        if (proj) {
                            proj->Activate();
                            proj->OpenItem(file);
                        }
                    }
                    ImGui::SameLine();
                    if (is2d) {
                        if (ImGui::Button(std::format("Make 3D##Make3D{}", uuid).c_str())) {
                            transform = std::make_unique<Transform3D>(transform);
                            goto _Leave;
                        }
                    }
                    else {
                        if (ImGui::Button(std::format("Make 2D##Make2D{}", uuid).c_str())) {
                            transform = std::make_unique<Transform2D>(transform);
                            goto _Leave;
                        }
                    }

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
                        ImGuiHistory::path.push(std::to_string(hash));
                        ImGuiHistory::path.push(uuid);

                        if (sci->inspectorViewComponent) {
                            sci->inspectorViewComponent(dynamic_cast<Component*>(iptr), obj->GetName(), (size_t)(obj.get()));
                        }
                        else {
                            RecursiveVisitClassInfo(orig_ptr, sci, [&uuid](std::shared_ptr<void> loc_ptr, std::shared_ptr<StaticClassInfo> ci)
                                {
                                    for (auto& p : ci->properties)
                                    {
                                        Type t = p.GetType(loc_ptr.get());

                                        ImGuiHistory::path.push(p.name);
                                        ImGui::DrawTypeVariable(p.name, t, (size_t)(loc_ptr.get()));
                                        ImGuiHistory::path.pop();
                                    }
                                    for (auto& p : ci->methods) {
                                        if (p.second->GetTypeInfoArgs().size() == 0 && p.second->GetReturnType().type_name == "void") {
                                            ImGui::TableNextRow(); ImGui::TableSetColumnIndex(0);
                                            ImGui::TextUnformatted(p.first.c_str());
                                            ImGui::TableSetColumnIndex(1);
                                            if (ImGui::Button(std::format("run##{}{}", p.first, (size_t)(loc_ptr.get())).c_str())) {
                                                p.second->Apply(loc_ptr.get());
                                            }
                                        }
                                    }
                                });

                        }

                        ImGuiHistory::path.pop();
                        ImGuiHistory::path.pop();

                        //ImGui::Columns(1); // Возвращаемся к одному столбцу
                        ImGui::EndTable();
                    }
                }
                _Leave:
                ImGui::PopID();
            }
            // Отображение компонентов в столбик
            for (auto& val : obj->GetComponentsSorted()) {

                bool alive = true;
                auto sci = StaticClassInfo::GetInfo(val.hash); 
                
                std::shared_ptr<void> orig_ptr = sci->cast_to_derived_from_component(val.component);
                auto typeName = sci->name;
                std::string uuid = val.component->GetUUID();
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
                        ImGuiHistory::path.push(std::to_string(sci->hash_code));
                        ImGuiHistory::path.push(uuid);

                        if (sci->inspectorViewComponent) {
                            sci->inspectorViewComponent(val.component.get(), obj->GetName(), (size_t)(obj.get()));
                        }
                        else {
                            RecursiveVisitClassInfo(orig_ptr, sci, [&uuid](std::shared_ptr<void> loc_ptr, std::shared_ptr<StaticClassInfo> ci)
                                {
                                    for (auto& p : ci->properties) 
                                    {
                                        Type t = p.GetType(loc_ptr.get());

                                        ImGuiHistory::path.push(p.name);
                                        ImGui::DrawTypeVariable(p.name, t, (size_t)(loc_ptr.get()));
                                        ImGuiHistory::path.pop();
                                    }
                                    for (auto& p : ci->methods) {
                                        if (p.second->GetTypeInfoArgs().size() == 0 && p.second->GetReturnType().type_name == "void") {
                                            ImGui::TableNextRow(); ImGui::TableSetColumnIndex(0);
                                            ImGui::TextUnformatted(p.first.c_str());
                                            ImGui::TableSetColumnIndex(1);
                                            if (ImGui::Button(std::format("run##{}{}", p.first, (size_t)(loc_ptr.get())).c_str())) {
                                                p.second->Apply(loc_ptr.get());
                                            }
                                        }
                                    }
                                });

                        }

                        ImGuiHistory::path.pop();
                        ImGuiHistory::path.pop();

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
            static bool shouldFocus = true;
            static bool showAddComponentWindow = false;
            static std::map<std::string, std::map<std::string, size_t>> folders;
             

            if (ImGui::Button("Add Component")) {
                showAddComponentWindow = !showAddComponentWindow;
                if(showAddComponentWindow) ImGui::SetNextWindowPos(ImGui::GetMousePos());
            }

            if (showAddComponentWindow) {
                // 1) Задаём стартовый размер при первом открытии
                ImGui::SetNextWindowSize(ImVec2(250, 350), ImGuiCond_FirstUseEver);
                // 2) Ограничения: минимум 300×200, максимум 800×600
                ImGui::SetNextWindowSizeConstraints(ImVec2(200, 200), ImVec2(300, 600));

                // Флаги: без заголовка, без рамки и без автоподгона под контент
                ImGuiWindowFlags flags =
                    ImGuiWindowFlags_NoTitleBar |
                    ImGuiWindowFlags_NoSavedSettings;
                    //ImGuiWindowFlags_NoCollapse |
                    //ImGuiWindowFlags_NoBringToFrontOnFocus; // по желанию
                
                ImRect windowRect;
                
                // Открываем окно; вторым параметром — указатель, чтобы можно было закрыть крестиком
                if (ImGui::Begin("##AddComponentWindow", &showAddComponentWindow, flags)) {

                    windowRect = ImGui::GetCurrentWindow()->Rect();

                    // При первом открытии ставим фокус на строку поиска
                    MouseModule::Lock();
                    if (shouldFocus) {
                        ImGui::SetKeyboardFocusHere();
                        shouldFocus = false;
                    }

                    // Поле поиска
                    ImGui::InputText("Search", &currentSearchQuery);

                    // Если строка поиска изменилась — пересобираем списки
                    if (currentSearchQuery != searchQuery) {
                        searchQuery = currentSearchQuery;
                        list.clear();
                        folders.clear();

                        if (searchQuery.empty()) {
                            // Группируем все компоненты по папкам
                            for (const auto& [key, value] : StaticClassInfo::GetTypeRegistry()) {
                                if (!value->is_component) continue;
                                const std::string& name = value->name;

                                auto sci = StaticClassInfo::GetInfo(key);
                                std::string path = sci->inspectorPathForComponent.string();
                                if (!path.empty() && path.back() == '/')
                                    path.pop_back();
                                if (path.empty())
                                    path = "Root";

                                folders[path][name] = key;
                            }
                        }
                        else {
                            // Плоский отфильтрованный список
                            for (const auto& [key, value] : StaticClassInfo::GetTypeRegistry()) {
                                if (!value->is_component) continue;
                                const std::string& name = value->name;
                                if (FindIgnoreCase(name, searchQuery)) {
                                    list[name] = key;
                                }
                            }
                        }
                    }

                    // Размер области с результатами
                    ImVec2 childSize(0, ImGui::GetContentRegionAvail().y);
                    ImGui::BeginChild("##components_scroll", childSize, false,
                        ImGuiWindowFlags_AlwaysVerticalScrollbar);

                    if (searchQuery.empty()) {
                        // Показываем дерево папок
                        for (auto& [folderName, items] : folders) {
                            if (ImGui::TreeNode(folderName.c_str())) {
                                ImGui::Indent();
                                for (auto& [name, hash] : items) {
                                    if (obj->HasComponent(hash)) continue;
                                    if (ImGui::Selectable(name.c_str())) {
                                        obj->AddComponent(hash);
                                        // Сброс состояния
                                        searchQuery.clear();
                                        currentSearchQuery.clear();
                                        shouldFocus = true;
                                        ImGui::CloseCurrentPopup(); // если где-то используется
                                        showAddComponentWindow = false;
                                    }
                                }
                                ImGui::Unindent();
                                ImGui::TreePop();
                            }
                        }
                    }
                    else {
                        // Плоский список по фильтру
                        for (auto& [name, hash] : list) {
                            if (obj->HasComponent(hash)) continue;
                            if (ImGui::Selectable(name.c_str())) {
                                obj->AddComponent(hash);
                                searchQuery.clear();
                                currentSearchQuery.clear();
                                shouldFocus = true;
                                ImGui::CloseCurrentPopup();
                                showAddComponentWindow = false;
                            }
                        }
                    }

                    ImGui::EndChild();

                    if (ImGui::IsKeyPressed(ImGuiKey_Escape)) {
                        showAddComponentWindow = false;
                        MouseModule::Unlock();
                    }

                }
                ImGui::End(); // конец окна

                if (ImGui::IsMouseClicked(0) && !ImGui::IsMouseHoveringRect(windowRect.Min, windowRect.Max))
                {
                    showAddComponentWindow = false;
                    MouseModule::Unlock();
                }

                // Если окно закрыли (клик по крестику) — сброс фокуса
                if (!showAddComponentWindow) {
                    shouldFocus = true;
                }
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
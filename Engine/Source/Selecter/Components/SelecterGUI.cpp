#include <Selecter/Components/SelecterGUI.hpp>
#include <Engine/Core/GameObject.hpp>
#include <ImGUI/ImGuiFileDialog.h>
#include <Engine/Window/Time.hpp>
#include <nlohmann/json.hpp>
#include <ImGUI/ImGUI.hpp>
#include <fstream>
#include <format>
#include <Engine/FileManager/FileManager.hpp>
#include <Editor/VisualStudio/VisualStudio.hpp>
#include <Engine/Window/Windower.hpp>
#include <Windows.h>
#include <WinUser.h>

using Json = nlohmann::json;

std::string GetDateTime() {
    std::time_t t = std::time(nullptr);
    std::tm* now = std::localtime(&t);
    auto now_c = std::chrono::system_clock::now();

    std::ostringstream wss;
    wss << std::put_time(now, "%d.%m.%Y %H:%M:%S.");
    return wss.str();
}

void SelecterGUI::Awake()
{
    auto path = ResourceManager::CreateFileM("ProjectsInfo.json");
    std::ifstream f(path);
    Json data;
    try {
        data = Json::parse(f);
    }
    catch (...) {

    }
    f.close();
    if (data.is_null()) return;

    Type::GetType(*this).FromJson(data);

    for (auto& u : projects) {
        projectData[u] = ProjectData();
        projectData[u].LoadProject(u);
    }
}

// Глобальные переменные для управления состоянием диалоговых окон
bool showCreateProjectDialog = false;
bool showFindProjectDialog = false;

std::string pathToNewProject;
bool showInputPopup = false;

void SelecterGUI::OnGUI() {
    ImGui::Begin("Selecter");
    ImGui::Text("Saved projects:");
    ImGui::Separator();

    if (projects.empty()) {
        ImGui::NewLine();
        ImGui::SameLine((ImGui::GetContentRegionAvail().x - ImGui::CalcTextSize("Empty").x) / 2);
        ImGui::Text("Empty");
    }
    else {
        size_t i{ 0 };
        for(auto it = projects.begin(); it != projects.end(); it++) {
            auto& u = *it;

            ImGui::Selectable(std::format("{}##{}", projectData[u].name.string(), i).c_str(), true);
            if (ImGui::IsItemClicked(ImGuiMouseButton_Left)) {
                //system((std::string("start engine.exe \"") + u + '"').c_str());
                ShellExecute(NULL, "open", "engine.exe", u.c_str(), NULL, SW_SHOW);
                ImGui::End();
                Windower::Close();
                return;
            }

            // Проверяем, была ли нажата правая кнопка мыши на этой кнопке
            if (ImGui::IsItemClicked(ImGuiMouseButton_Right)) {
                ImGui::OpenPopup(std::format("{}##{}", "options", i).c_str());
            }

            // Отображаем контекстное меню
            if (ImGui::BeginPopup(std::format("{}##{}", "options", i).c_str())) {
                if (ImGui::MenuItem("Rename")) {
                
                }
                if (ImGui::MenuItem("Delete")) {
                    projects.erase(it);
                    SaveProjectsFile();
                    ImGui::EndPopup();
                    break;
                }
                ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 0.0f, 0.0f, 1.0f));
                if (ImGui::MenuItem("Force delete")) {
                    ResourceManager::DeleteFileM(fs::path(u).parent_path());
                    projects.erase(it);
                    SaveProjectsFile();
                    ImGui::PopStyleColor();
                    ImGui::EndPopup();
                    break;
                }
                ImGui::PopStyleColor();
                ImGui::EndPopup();
            }

            i++;
        }
    }

    ImGui::Separator();

    // Кнопка "Create project"
    if (ImGui::Button("Create project")) {
        showCreateProjectDialog = true; // Показать диалог создания проекта
    }

    ImGui::SameLine(ImGui::GetContentRegionAvail().x - ImGui::CalcTextSize("Find project").x);

    // Кнопка "Find project"
    if (ImGui::Button("Find project")) {
        showFindProjectDialog = true; // Показать диалог поиска проекта
    }

    ImGui::End();

    IGFD::FileDialogConfig conf;
    conf.countSelectionMax = 1;
    conf.flags |= ImGuiFileDialogFlags_DisableThumbnailMode;
    
    // Диалог создания проекта
    if (showCreateProjectDialog) {
        ImGuiFileDialog::Instance()->OpenDialog(
            "CreateProjectDialog",
            "Select Project Location",
            0,
            conf
        ); 
    }

    // Диалог поиска проекта
    if (showFindProjectDialog) {
        ImGuiFileDialog::Instance()->OpenDialog(
            "FindProjectDialog",
            "Find Project File",
            ".proj"
        );
    }

    // Отображение диалога создания проекта
    if (ImGuiFileDialog::Instance()->Display("CreateProjectDialog")) {
        if (ImGuiFileDialog::Instance()->IsOk()) {
            pathToNewProject = ImGuiFileDialog::Instance()->GetCurrentPath();

            showInputPopup = true;
            ImGuiFileDialog::Instance()->Close();
            showCreateProjectDialog = false;
        }
        else {
            ImGuiFileDialog::Instance()->Close();
            showCreateProjectDialog = false;
        }
    }

    // Открываем новое окно для ввода имени проекта
    if (showInputPopup) {
        ImGui::OpenPopup("Enter Project Name");
    }

    if (ImGui::BeginPopupModal("Enter Project Name", &showInputPopup, ImGuiWindowFlags_AlwaysAutoResize)) {
        static std::string projectName; // Буфер для ввода имени проекта
        static std::string calculatedPath;

        ImGui::Text("Enter the name of your new project:");
        
        if (ResourceManager::Exists(calculatedPath)) {
            ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 0.0f, 0.0f, 1.0f));
            ImGui::InputText("##ProjectName", &projectName);
            if (projectName.empty()) {
                ImGui::Text("Project name cannot be empty!");
            }
            else {
                ImGui::Text("A project with this name already exists!");
            }
            ImGui::PopStyleColor();
        }
        else {
            ImGui::InputText("##ProjectName", &projectName);
            if (projectName.empty()) {
                ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 0.0f, 0.0f, 1.0f));
                ImGui::Text("Project name cannot be empty!");
                ImGui::PopStyleColor();
            }
        }

        calculatedPath = pathToNewProject + '\\' + projectName + '\\' + projectName + ".proj";

        if (ImGui::Button("Create") && !projectName.empty() && !ResourceManager::Exists(calculatedPath)) {
            showInputPopup = false;

            auto path = ResourceManager::CreateFileM(pathToNewProject + '\\' + projectName + '\\' + projectName + ".proj");
                    
            projects.insert(path.string());

            auto& proj = projectData[path.string()] = ProjectData();
            proj.name = projectName;
            proj.path = path;
            proj.date = GetDateTime();

            proj.SaveProject();

            ResourceManager::AtomicFileWrite(path.parent_path()/"imgui.ini", [&](std::ofstream& f)
                {
                    f << R"([Window][DockSpace]
Pos=0,0
Size=1920,991
Collapsed=0

[Window][Over View Port]
Pos=237,0
Size=1153,52
Collapsed=0
DockId=0x00000008,0

[Window][Performance Profiler]
Pos=1390,0
Size=530,893
Collapsed=0
DockId=0x0000000A,2

[Window][Statistics]
Pos=0,0
Size=237,181
Collapsed=0
DockId=0x00000005,0

[Window][File Manager]
Pos=237,628
Size=1153,363
Collapsed=0
DockId=0x00000007,1

[Window][Console]
Pos=237,628
Size=1153,363
Collapsed=0
DockId=0x00000007,0

[Window][Hierarchy]
Pos=0,181
Size=237,810
Collapsed=0
DockId=0x00000006,0

[Window][Inspector]
Pos=1390,0
Size=530,893
Collapsed=0
DockId=0x0000000A,0

[Window][All components]
Pos=1390,0
Size=530,893
Collapsed=0
DockId=0x0000000A,1

[Window][Audio Player]
Pos=0,607
Size=275,384
Collapsed=0
DockId=0x00000001,0

[Window][GameWindow]
Pos=237,52
Size=1153,576
Collapsed=0
DockId=0x0000000D,0

[Window][Compile helper]
Pos=1390,893
Size=530,98
Collapsed=0
DockId=0x0000000E,0

[Window][Debug##Default]
Pos=60,60
Size=400,400
Collapsed=0

[Docking][Data]
DockSpace           ID=0x14621557 Window=0x3DA2F1DE Pos=0,0 Size=1920,991 Split=X
  DockNode          ID=0x0000000B Parent=0x14621557 SizeRef=1390,991 Split=X
    DockNode        ID=0x00000003 Parent=0x0000000B SizeRef=237,991 Split=Y Selected=0x553E127E
      DockNode      ID=0x00000005 Parent=0x00000003 SizeRef=231,181 Selected=0x553E127E
      DockNode      ID=0x00000006 Parent=0x00000003 SizeRef=231,810 Selected=0xBABDAE5E
    DockNode        ID=0x00000004 Parent=0x0000000B SizeRef=1153,991 Split=X
      DockNode      ID=0x00000001 Parent=0x00000004 SizeRef=236,991 Selected=0xBABDAE5E
      DockNode      ID=0x00000002 Parent=0x00000004 SizeRef=1684,991 Split=Y
        DockNode    ID=0x00000008 Parent=0x00000002 SizeRef=1689,52 Selected=0xEA52331B
        DockNode    ID=0x00000009 Parent=0x00000002 SizeRef=1689,939 Split=Y
          DockNode  ID=0x0000000D Parent=0x00000009 SizeRef=1207,576 CentralNode=1 Selected=0x834F1B15
          DockNode  ID=0x00000007 Parent=0x00000009 SizeRef=1207,363 Selected=0xEA83D666
  DockNode          ID=0x0000000C Parent=0x14621557 SizeRef=530,991 Split=Y Selected=0x36DC96AB
    DockNode        ID=0x0000000A Parent=0x0000000C SizeRef=530,893 Selected=0x36DC96AB
    DockNode        ID=0x0000000E Parent=0x0000000C SizeRef=530,98 Selected=0xB9A5898E

)";
                }
            );
            SaveProjectsFile();

            auto vcproj = VisualStudio::CreateProject(pathToNewProject + '\\' + projectName);
            if (vcproj) {
                vcproj->Save();
                VisualStudio::VisualProject::WaitForVisualStudioToBeReady(*vcproj);
                vcproj->Close();
            }
        }

        ImGui::SameLine();
        if (ImGui::Button("Cancel")) {
            showInputPopup = false;
        }

        ImGui::EndPopup();
    }

    // Отображение диалога поиска проекта
    if (ImGuiFileDialog::Instance()->Display("FindProjectDialog")) {
        if (ImGuiFileDialog::Instance()->IsOk()) {
            std::string filePathName = ImGuiFileDialog::Instance()->GetFilePathName();

            projects.insert(filePathName);

            SaveProjectsFile();

            ImGuiFileDialog::Instance()->Close();
            showFindProjectDialog = false;
        }
        else {
            ImGuiFileDialog::Instance()->Close();
            showFindProjectDialog = false;
        }
    }
}

void SelecterGUI::SaveProjectsFile()
{
    ResourceManager::AtomicFileWrite("ProjectsInfo.json", [&](std::ofstream& f) 
        {
            Json data = Type::GetType(*this).ToJson();
            f << data;
        }
    );
}

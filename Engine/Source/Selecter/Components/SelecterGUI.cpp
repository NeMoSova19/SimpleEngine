#include <Engine/FileManager/ResourceManager.hpp>
#include <Selecter/Components/SelecterGUI.hpp>
#include <Engine/System/GameObject.hpp>
#include <ImGUI/ImGuiFileDialog.h>
#include <Engine/System/Time.hpp>
#include <nlohmann/json.hpp>
#include <ImGUI/ImGUI.hpp>
#include <fstream>
#include <format>
#include <Engine/Window/Windower.hpp>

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
    auto path = ResourceManager::CreateFile("ProjectsInfo.json");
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
                system((std::string("start engine.exe \"") + u + '"').c_str());
                Windower::Close();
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
                    ResourceManager::DeleteFile(fs::path(u).parent_path());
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

            auto path = ResourceManager::CreateFile(pathToNewProject + '\\' + projectName + '\\' + projectName + ".proj");
                    
            projects.insert(path.string());

            auto& proj = projectData[path.string()] = ProjectData();
            proj.name = projectName;
            proj.path = path;
            proj.date = GetDateTime();
            proj.SaveProject();

            SaveProjectsFile();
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
            std::string filePath = ImGuiFileDialog::Instance()->GetCurrentPath();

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
    auto path = ResourceManager::CreateFile("ProjectsInfo.json");
    std::ofstream f(path);
    Json data = Type::GetType(*this).ToJson();
    f << data;
    f.close();
}

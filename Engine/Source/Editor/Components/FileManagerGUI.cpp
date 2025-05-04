#include <Editor/Components/FileManagerGUI.hpp>
#include <ImGUI/ImGUI.hpp>
#include <Engine/FileManager/FileManager.hpp>
#include <Editor/VisualStudio/VisualStudio.hpp>

extern bool IsCPPExtension(fs::path ext);

void FileManagerGUI::OnGUI() {
    static std::string script_name;
    static std::string script_path;

    if (ImGui::Begin("File Manager")) {

        if (ImGui::Button("Back") && current_path.has_parent_path() && current_path != fs::current_path()) {
            current_path = current_path.parent_path();
            RefreshDirectory();
        }

        ImGui::SameLine();
        std::string rel = current_path.string(); rel = rel.substr(fs::current_path().parent_path().string().size() + 1);
        ImGui::Text(rel.c_str());
        ImGui::Separator();

        ImGui::BeginChild("FileList", ImVec2(0, 0), true, ImGuiWindowFlags_AlwaysVerticalScrollbar);

        ImGuiWindow* current = GImGui->CurrentWindow;

        if (ImGui::BeginPopupContextWindow("EmptyContextMenu", ImGuiPopupFlags_MouseButtonRight)) {
            if (ImGui::MenuItem("New File")) {
                ImGui::OpenPopupEx(current->GetID("Create File"));
            }
            if (ImGui::MenuItem("New Folder")) {
                ImGui::OpenPopupEx(current->GetID("Create Folder"));
            }
            if (ImGui::MenuItem("Add C++ script")) {
                ImGui::OpenPopupEx(current->GetID("Add C++ script"));
                script_name = "Script";
                script_path = current_path.string();
            }
            ImGui::EndPopup();
        }

        if (ImGui::BeginPopupModal("Create File", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
            static std::string buf;
            ImGui::InputText("File Name", &buf);

            if (ImGui::Button("Create")) {
                ResourceManager::CreateFileM(current_path / buf);
                ImGui::CloseCurrentPopup();
            }
            ImGui::SameLine();
            if (ImGui::Button("Cancel")) {
                ImGui::CloseCurrentPopup();
            }
            ImGui::EndPopup();
        }

        if (ImGui::BeginPopupModal("Create Folder", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
            static std::string buf;
            ImGui::InputText("Folder Name", &buf);

            if (ImGui::Button("Create")) {
                ResourceManager::CreateFolder(current_path / buf);
                ImGui::CloseCurrentPopup();
            }
            ImGui::SameLine();
            if (ImGui::Button("Cancel")) {
                ImGui::CloseCurrentPopup();
            }
            ImGui::EndPopup();
        }

        if (ImGui::BeginPopupModal("Add C++ script", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {

            ImGui::Text("Name:");
            ImGui::SameLine();
            ImGui::InputText("###Script Name", &script_name);

            //ImGui::Text("Path:");
            //ImGui::SameLine();
            //ImGui::InputText("###Script Path", &script_path);
            //ImGui::SameLine();
            //ImGui::Button("Folder###1212nejwndsfnnsdsdsc");

            ImGui::Text("Header file:");
            ImGui::SameLine();
            ImGui::Text(std::format("{}\\{}.hpp", script_path, script_name).c_str());

            ImGui::Text("Source file:");
            ImGui::SameLine();
            ImGui::Text(std::format("{}\\{}.cpp", script_path, script_name).c_str());


            if (ImGui::Button("Create")) {

                auto proj = VisualStudio::AnyOpenProject(fs::current_path());
                if (proj) {
                    proj->WaitForVisualStudioToBeReady(*proj, "File.NewFile");
                    proj->CreateItem(fs::path(script_path) / fs::path(script_name).replace_extension(".cpp"));
                    proj->WaitForVisualStudioToBeReady(*proj, "File.NewFile");
                    proj->CreateItem(fs::path(script_path) / fs::path(script_name).replace_extension(".hpp"));
                    proj->Activate();
                }

                ImGui::CloseCurrentPopup();
            }
            ImGui::SameLine();
            if (ImGui::Button("Cancel")) {
                ImGui::CloseCurrentPopup();
            }
            ImGui::EndPopup();
        }

        float window_width = ImGui::GetContentRegionAvail().x;
        int columns = std::max(1, static_cast<int>(window_width / (icon_width + ImGui::GetStyle().ItemSpacing.x)));

        int items_in_row = 0;
        int index = 0;
        ImVec4 dir_color{ 255 / 255.f, 190 / 255.f, 56 / 255.f, 1.f };
        ImVec4 file_color{ 99 / 255.f, 35 / 255.f, 251 / 255.f, 1.f };

        mutex.lock();
        for (const auto& entry : directory_entries) {
            const std::string& name = entry.path().filename().string();
            bool is_directory = entry.is_directory();
            std::string unique_name = name + "##" + std::to_string(index);

            ImGui::PushStyleColor(ImGuiCol_Button, is_directory ? dir_color : file_color);

            if (ImGui::Button(unique_name.c_str(), ImVec2(icon_width, icon_height))) {
                if (is_directory) {
                    current_path /= name;
                    ImGui::PopStyleColor(1);
                    RefreshDirectory();
                    break;
                }
                else {
                    selected_file = entry.path().string();
                }
            }
            ImGui::PopStyleColor(1);

            if (!is_directory && ImGui::BeginDragDropSource(ImGuiDragDropFlags_SourceAllowNullID)) {
                static fs::path path;
                path = entry.path();
                ImGui::SetDragDropPayload("FILE_PATH", &path, sizeof(path));
                ImGui::Text("Dragging: %s", name.c_str());
                ImGui::EndDragDropSource();
            }

            if (ImGui::BeginPopupContextItem(unique_name.c_str())) {
                if (ImGui::MenuItem("Open")) {
                    system(std::format("start {}", entry.path().string()).c_str());
                }
                if (ImGui::MenuItem("Rename")) {
                    rename_file = name;
                    ImGui::OpenPopupEx(current->GetID(std::format("Rename File##{}", index).c_str()));
                }
                if (ImGui::MenuItem("Delete")) {
                    fs::path cur = entry.path();
                    if (IsCPPExtension(cur.extension())) {
                        auto proj = VisualStudio::AnyOpenProject(fs::current_path());
                        if (proj) {
                            proj->WaitForVisualStudioToBeReady(*proj, "File.NewFile");
                            proj->DeleteItem(cur);
                        }
                    }
                    else {
                        fs::remove(entry.path());
                    }
                    ImGui::EndPopup();
                    break;
                }
                ImGui::EndPopup();
            }

            if (ImGui::BeginPopupModal(std::format("Rename File##{}", index).c_str(), nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
                static std::string buf;
                ImGui::InputText("New Name", &buf);

                if (ImGui::Button("Rename")) {
                    fs::rename(current_path / rename_file, current_path / buf);
                    ImGui::CloseCurrentPopup();
                    ImGui::EndPopup();
                    break;
                }
                ImGui::SameLine();
                if (ImGui::Button("Cancel")) {
                    ImGui::CloseCurrentPopup();
                }
                ImGui::EndPopup();
            }

            items_in_row++;
            if (items_in_row < columns) {
                ImGui::SameLine();
            }
            else {
                items_in_row = 0;
            }
            index++;
        }
        mutex.unlock();

        ImGui::EndChild();
    }
    ImGui::End();

}

void FileManagerGUI::OnDestroy()
{
    //ResourceManager::EraseCallbackOnFileSystemEdit(callback);
}

void FileManagerGUI::Awake()
{
    current_path = fs::current_path();
    RefreshDirectory();
    fileManager_sub += ResourceManager::onFileSystemEdit.Add(this, &FileManagerGUI::OnRefreshDirectory);
}

void FileManagerGUI::Start()
{
    //callback = ResourceManager::AddCallbackOnFileSystemEdit([this]);
}

void FileManagerGUI::RefreshDirectory() {
    directory_entries.clear();
    for (const auto& entry : fs::directory_iterator(current_path)) {
        directory_entries.insert(entry);
    }
}

void FileManagerGUI::OnRefreshDirectory(DirectoryWatcher::FileEventType, fs::path, fs::path)
{
    mutex.lock();
    RefreshDirectory();
    mutex.unlock();
}


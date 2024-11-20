#include <Editor/Components/FileManagerGUI.hpp>
#include <ImGUI/ImGUI.hpp>



void FileManagerGUI::OnGUI()
{
    ImGui::Begin("File Manager", NULL);

    ImGui::Text("Current Path: %s", current_path.string().c_str());
    ImGui::Separator();

    if (ImGui::Button("Back") && current_path.has_parent_path()) {
        current_path = current_path.parent_path();
        RefreshDirectory();
    }

    ImGui::SameLine();
    if (ImGui::Button("Refresh")) {
        RefreshDirectory();
    }
    ImGui::Separator();

    ImGui::BeginChild("FileList", ImVec2(0, 0), true, ImGuiWindowFlags_AlwaysVerticalScrollbar);

    if (ImGui::BeginPopupContextWindow("ContextMenu", ImGuiPopupFlags_MouseButtonRight)) {
        if (ImGui::MenuItem("Create")) {

        }
        ImGui::EndPopup();
    }

    float window_width = ImGui::GetContentRegionAvail().x;

    int columns = std::max(1, static_cast<int>(window_width / (icon_width + ImGui::GetStyle().ItemSpacing.x)));

    int items_in_row = 0;
    int index = 0;
    ImVec4 dir_color{ 255 / 255.f, 190 / 255.f, 56 / 255.f, 1.f };
    ImVec4 file_color{ 99 / 255.f, 35 / 255.f, 251 / 255.f, 1.f };

    for (const auto& entry : directory_entries) {
        const std::string& name = entry.path().filename().string();
        bool is_directory = entry.is_directory();

        // Уникальный идентификатор для каждого элемента
        std::string unique_name = name + "##" + std::to_string(index);

        // Начинаем создание значка

        ImGui::PushStyleColor(ImGuiCol_Button, is_directory ? dir_color : file_color);
        if (ImGui::Button(unique_name.c_str(), ImVec2(icon_width, icon_height))) {
            if (is_directory) {
                current_path /= name;
                ImGui::PopStyleColor(1);
                RefreshDirectory();
                break;
            }
            else {
                selected_file = name;
            }
        }
        ImGui::PopStyleColor(1);

        //Контекстное меню по правому клику
        if (ImGui::BeginPopupContextItem(unique_name.c_str())) {
            if (ImGui::MenuItem("Rename")) {
                rename_file = name; // сохраняем имя файла, который будет переименовываться
                ImGui::OpenPopup("Rename File"); // открываем модальное окно для переименования
            }

            // Копирование
            if (ImGui::MenuItem("Copy")) {
                copy_file = entry.path(); // сохраняем путь для копирования
            }

            // Удаление
            if (ImGui::MenuItem("Delete")) {
                fs::remove(entry.path()); // удаляем файл
                RefreshDirectory();       // обновляем отображение
            }

            ImGui::EndPopup();
        }


        // Переход к следующему элементу в строке
        items_in_row++;
        if (items_in_row < columns) {
            ImGui::SameLine(); // Переход к следующему элементу в той же строке
        }
        else {
            items_in_row = 0; // Переход к новой строке
        }
        index++;
    }
    ImGui::EndChild();
    ImGui::End();
}

void FileManagerGUI::Start()
{
    RefreshDirectory();
}

void FileManagerGUI::RefreshDirectory() {
    directory_entries.clear();
    for (const auto& entry : fs::directory_iterator(current_path)) {
        directory_entries.insert(entry);
    }
}


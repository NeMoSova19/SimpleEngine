#pragma once
#include <Engine/System/Component.hpp>
#include <filesystem>
namespace fs = std::filesystem;

struct FileManagerGUI : public virtual GraphicComponent {

    fs::path current_path{"."};
    fs::path copy_file;
    std::string selected_file;
    std::string rename_file;
    std::vector<fs::directory_entry> directory_entries;
    const float icon_width = 80.0f;
    const float icon_height = 25.0f;

	void OnGUI() override;

    void RefreshDirectory();
    
};
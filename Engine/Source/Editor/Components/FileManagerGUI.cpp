#include <Editor/Components/FileManagerGUI.hpp>
#include <ImGUI/ImGUI.hpp>
#include <Engine/FileManager/FileManager.hpp>
#include <Editor/VisualStudio/VisualStudio.hpp>
#include <Windows.h>

extern bool IsCPPExtension(fs::path ext);


GLuint IconToGLTexture_ARGB(HICON hIcon, int w, int h) {
    // 1) Создаём DIBSection
    BITMAPINFO bi = {};
    bi.bmiHeader.biSize = sizeof(bi.bmiHeader);
    bi.bmiHeader.biWidth = w;
    bi.bmiHeader.biHeight = -h;   // отрицательный для top-down
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;   // ARGB
    bi.bmiHeader.biCompression = BI_RGB;

    void* pvBits = nullptr;
    HDC hdcScreen = GetDC(NULL);
    HBITMAP hDIB = CreateDIBSection(hdcScreen, &bi, DIB_RGB_COLORS, &pvBits, NULL, 0);
    HDC hdcMem = CreateCompatibleDC(hdcScreen);
    SelectObject(hdcMem, hDIB);
    
    // 2) Рисуем иконку (с альфой)
    DrawIconEx(hdcMem, 0, 0, hIcon, w, h, 0, NULL, DI_NORMAL);

    // 3) Создаём и заполняем OpenGL-текстуру
    GLuint tex = 0;
    glCreateTextures(GL_TEXTURE_2D, 1, &tex);

    // Выделяем память под 1 уровень мип-карты
    glTextureStorage2D(tex, 1, GL_RGBA8, w, h);

    // Копируем данные напрямую из DIBSection (BGRA → RGBA8)
    glTextureSubImage2D(tex, 0, 0, 0, w, h, GL_BGRA, GL_UNSIGNED_BYTE, pvBits);

    // Устанавливаем параметры фильтрации и обёртки
    glTextureParameteri(tex, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTextureParameteri(tex, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTextureParameteri(tex, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTextureParameteri(tex, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    // Генерируем мипмапы
    glGenerateTextureMipmap(tex);

    // 4) Очистка ресурсов GDI
    DeleteDC(hdcMem);
    ReleaseDC(NULL, hdcScreen);
    DeleteObject(hDIB);

    return tex;
}

struct IconTexture {
    IconTexture(GLuint id)
        : id(id)
    {
    }
    ~IconTexture() {
        glDeleteTextures(1, &id);
    }
    GLuint id;
};

// Получить иконку для папки
std::shared_ptr<IconTexture> GetFolderIcon()
{
    SHFILEINFO sfi = {};
    UINT flags = SHGFI_ICON | SHGFI_LARGEICON | SHGFI_USEFILEATTRIBUTES;
    // Передаём любой фиктивный путь, но с атрибутом DIRECTORY
    SHGetFileInfoW(
        L"dummy_folder",             // строка не важна
        FILE_ATTRIBUTE_DIRECTORY,    // папка
        &sfi, sizeof(sfi),
        flags
    );

    int w = 64, h = 64;
    GLuint tex = IconToGLTexture_ARGB(sfi.hIcon, w, h);
    DestroyIcon(sfi.hIcon);
    return std::make_shared<IconTexture>(tex);
}

std::shared_ptr<IconTexture> GetSystemIconTexture(const fs::path& ext) {
    //SHFILEINFO sfi = {};
    //SHGetFileInfoW(p.c_str(), 0, &sfi, sizeof(sfi),
    //    SHGFI_ICON | SHGFI_LARGEICON);
    
    SHFILEINFO sfi = {};
    // Используем SHGFI_USEFILEATTRIBUTES, чтобы не смотреть на реальный файл
    UINT flags = SHGFI_ICON | SHGFI_LARGEICON | SHGFI_USEFILEATTRIBUTES;
    SHGetFileInfoW(
        ext.c_str(),           // строка вида L".cpp" или L".txt"
        FILE_ATTRIBUTE_NORMAL,       // атрибут, неважен конкретный файл
        &sfi, sizeof(sfi),
        flags
    );

    int w = 64, h = 64;
    GLuint tex = IconToGLTexture_ARGB(sfi.hIcon, w, h);
    DestroyIcon(sfi.hIcon);

    return std::make_shared<IconTexture>(tex);
}


void FileManagerGUI::OnGUI() {
    static std::string script_name;
    static std::string script_path;
    static std::unordered_map<fs::path, std::shared_ptr<IconTexture>> icons;

    // Slider state
    static int icon_size = 50;
    static int text_max_length = 15;

    if (ImGui::Begin("File Manager", 0, ImGuiWindowFlags_NoScrollbar)) {
        // Back button and path display
        if (ImGui::Button("Back") && current_path.has_parent_path() && current_path != fs::current_path()) {
            current_path = current_path.parent_path();
            RefreshDirectory();
        }
        ImGui::SameLine();
        std::string rel = current_path.string();
        rel = rel.substr(fs::current_path().parent_path().string().size() + 1);
        ImGui::Text(rel.c_str());

        //ImGui::SameLine();
        ImGui::Text("Icon Size"); ImGui::SameLine();
        ImGui::PushItemWidth(75*2);
        ImGui::SliderInt("##icon_slider", &icon_size, 25, 100);
        ImGui::PopItemWidth();
        
        ImGui::SameLine();
        
        ImGui::Text("Name Length"); ImGui::SameLine();
        ImGui::PushItemWidth(25*4);
        ImGui::SliderInt("##text_slider", &text_max_length, 5, 30);
        ImGui::PopItemWidth();
        
        ImGui::Separator();

        // File list
        ImGui::BeginChild("FileList", ImVec2(0, 0), true, ImGuiWindowFlags_AlwaysVerticalScrollbar);
        ImGuiWindow* current = GImGui->CurrentWindow;
        // Context menus (empty space)
        if (ImGui::BeginPopupContextWindow("EmptyContextMenu", ImGuiPopupFlags_MouseButtonRight | ImGuiWindowFlags_NoSavedSettings)) {
            if (ImGui::MenuItem("New File"))            ImGui::OpenPopupEx(current->GetID("Create File"));
            if (ImGui::MenuItem("New Folder"))          ImGui::OpenPopupEx(current->GetID("Create Folder"));
            if (ImGui::MenuItem("Add C++ script")) {
                ImGui::OpenPopupEx(current->GetID("Add C++ script"));
                script_name = "Script";
                script_path = current_path.string();
            }
            ImGui::EndPopup();
        }
        // (Popups code unchanged...)

        float window_width = ImGui::GetContentRegionAvail().x;
        int columns = std::max(1, static_cast<int>(window_width / (icon_size + ImGui::GetStyle().ItemSpacing.x)));
        int items_in_row = 0;
        int index = 0;
        ImVec4 dir_color{ 1.0f, 190 / 255.f, 56 / 255.f, 1.f };
        ImVec4 file_color{ 99 / 255.f, 35 / 255.f, 251 / 255.f, 1.f };

        mutex.lock();
        for (const auto& entry : directory_entries) {
            const fs::path& p = entry.path();
            // Получаем атрибуты файла
            DWORD attrs = GetFileAttributesW(p.c_str());
            if (attrs == INVALID_FILE_ATTRIBUTES) {
                // Ошибка чтения атрибутов, можно пропустить или обработать
                continue;
            }

            bool isHidden = (attrs & FILE_ATTRIBUTE_HIDDEN) != 0;
            bool isSystem = (attrs & FILE_ATTRIBUTE_SYSTEM) != 0;

            if (isHidden || isSystem) {
                // Это скрытый или системный файл
                // Пропускаем отображение или отмечаем особым цветом:
                continue;
            }

            std::string name = entry.path().filename().string();
            bool is_directory = entry.is_directory();
            std::string unique_name = name + "##" + std::to_string(index);

            // Truncate if too long
            std::string display_name = name;
            if ((int)name.size() > text_max_length) {
                display_name = name.substr(0, text_max_length);
            }

            if (entry.is_directory()) {
                static std::shared_ptr<IconTexture> folder = GetFolderIcon();

                ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0, 0, 0, 0));
                ImGui::BeginGroup();

                ImGui::ImageButton(unique_name.c_str(), (ImTextureID)folder->id, ImVec2(icon_size, icon_size));
            }
            else {
                fs::path key = entry.path().extension();
                if (key.empty()) {
                    key = "dummy";
                }
                if (!icons.contains(key)) icons[key] = GetSystemIconTexture(key);

                ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0, 0, 0, 0));
                ImGui::BeginGroup();

                ImGui::ImageButton(unique_name.c_str(), (ImTextureID)icons[key]->id, ImVec2(icon_size, icon_size));
            }

            // теперь проверяем, наведен ли курсор на последний элемент и произошёл ли двойной клик
            if (ImGui::IsItemHovered() && ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left)) {
                // обработка двойного клика
                if (is_directory) {
                    current_path /= name;
                    RefreshDirectory();
                    ImGui::EndGroup();
                    ImGui::PopStyleColor();
                    break;
                }
                else {
                    selected_file = entry.path().string();
                }
            }

            // Centered, wrapped text
            float wrap_w = icon_size;
            ImVec2 text_sz = ImGui::CalcTextSize(display_name.c_str(), nullptr, true, wrap_w);
            float offset_x = (icon_size - text_sz.x) * 0.5f;
            ImVec2 cursor = ImGui::GetCursorPos();
            ImGui::SetCursorPosX(cursor.x + offset_x);
            ImGui::PushTextWrapPos(ImGui::GetCursorPosX() + wrap_w);
            ImGui::TextWrapped("%s", display_name.c_str());
            ImGui::PopTextWrapPos();

            ImGui::EndGroup();
            ImGui::PopStyleColor();

            // Drag-drop source
            if (!is_directory && ImGui::BeginDragDropSource(ImGuiDragDropFlags_SourceAllowNullID)) {
                static fs::path path;
                path = entry.path();
                ImGui::SetDragDropPayload("FILE_PATH", &path, sizeof(path));
                ImGui::Text("Dragging: %s", name.c_str());
                ImGui::EndDragDropSource();
            }

            // Context per item (Open, Rename, Delete) unchanged...

            if (++items_in_row < columns) ImGui::SameLine();
            else items_in_row = 0;
            ++index;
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

void FileManagerGUI::OnRefreshDirectory(FileSystemEventType, fs::path)
{
    mutex.lock();
    RefreshDirectory();
    mutex.unlock();
}


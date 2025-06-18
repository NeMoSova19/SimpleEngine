#include <Editor/Components/OverViewPortGUI.hpp>
#include <ImGUI/ImGUI.hpp>
#include <Engine/Scene/SceneManager.hpp>
#include <Engine/Core/GameObject.hpp>
#include <Engine/Components/Camera/Camera.hpp>

void OverViewPortGUI::Awake()
{
}

void AlignForWidth(float width, float alignment = 0.5f)
{
	ImGuiStyle& style = ImGui::GetStyle();
	float avail = ImGui::GetContentRegionAvail().x;
	float off = (avail - width) * alignment;
	if (off > 0.0f)
		ImGui::SetCursorPosX(ImGui::GetCursorPosX() + off);
}

void OverViewPortGUI::OnGUI()
{
    // Начало окна без рамок и заголовков
    ImGui::Begin("Over View Port", 0,
        ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoTitleBar |
        ImGuiWindowFlags_NoNavFocus | ImGuiWindowFlags_NoNav |
        ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoDecoration
    );

    // Сохраняем текущий стиль
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0)); // Убираем внутренние отступы
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(5, 0));   // Уменьшаем интервал между элементами

    // Выравнивание кнопок по центру
    ImGuiStyle& style = ImGui::GetStyle();
    float width = 0.0f;

    if (steps) {
        physicsActive = false;
        pause = true;
        steps = false;
    }

    if (physicsActive || pause) {
        if (!pause) {
            width += ImGui::CalcTextSize("Pause").x;
        }
        else {
            width += ImGui::CalcTextSize("Play").x;
            width += style.ItemSpacing.x;
            width += ImGui::CalcTextSize("Step").x;
        }
        width += style.ItemSpacing.x;
        width += ImGui::CalcTextSize("Stop").x;
    }
    else {
        width += ImGui::CalcTextSize("Start").x;
        width += style.ItemSpacing.x;
        width += ImGui::CalcTextSize("Debug").x;
    }

    AlignForWidth(width);

    if (physicsActive || pause) {
        if (physicsActive && !pause) {
            if (ImGui::Button("Pause")) {
                physicsActive = false;
                pause = true;
            }
        }
        else if (!physicsActive && pause) {
            if (ImGui::Button("Play")) {
                physicsActive = true;
                pause = false;
            }
        }
        ImGui::SameLine();
        if (pause) {
            if (ImGui::Button("Step")) {
                physicsActive = true;
                pause = false;
                steps = true;
            }
        }
        ImGui::SameLine();
        if (ImGui::Button("Stop")) {
            physicsActive = false;
            pause = false;
            SceneManager::Reload();
            style.Colors[ImGuiCol_WindowBg].w = 1.f;
            //GameObject::FindByName("EditorCamera")->GetComponent<Camera>()->SetActive(true);
        }
    }
    else {
        if (ImGui::Button("Start")) {
            FileObject::SaveAllFileObjects();
            SceneManager::Save();
            physicsActive = true;
            pause = false;
            style.Colors[ImGuiCol_WindowBg].w = 0.5f;
            //GameObject::FindByName("EditorCamera")->GetComponent<Camera>()->SetActive(false);
        }

        ImGui::SameLine();

        if (ImGui::Button("Debug")) {
            FileObject::SaveAllFileObjects();
            SceneManager::Save();
            style.Colors[ImGuiCol_WindowBg].w = 0.5f;
            //GameObject::FindByName("EditorCamera")->GetComponent<Camera>()->SetActive(false);

            physicsActive = false;
            pause = true;
            steps = false;
        }
    }

    // Восстанавливаем стиль
    ImGui::PopStyleVar(2);

    // Завершение окна
    ImGui::End();
}

void OverViewPortGUI::OnDestroy()
{
}

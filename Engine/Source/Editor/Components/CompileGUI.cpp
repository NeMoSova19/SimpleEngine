#include <Editor/Components/CompileGUI.hpp>
#include <Engine/FileManager/FileManager.hpp>

bool IsCPPExtension(fs::path ext) {
	if (ext == ".c") return true;
	if (ext == ".cpp") return true;
	if (ext == ".h") return true;
	if (ext == ".hpp") return true;
	return false;
}

void CompileGUI::Start()
{
	//callback = ResourceManager::AddCallbackOnFileSystemEdit(
	//	[this](DirectoryWatcher::FileEventType ft, fs::path p1, fs::path p2)
	//	{
	//		if (!auto_compile) return;
	//		if (ft == DirectoryWatcher::FileEventType::FILE_RENAMED) {
	//			if (IsCPPExtension(p1.extension()) || IsCPPExtension(p2.extension())) {
	//				Compile();
	//				return;
	//			}
	//			return;
	//		}
	//		if (IsCPPExtension(p1.extension())) {
	//			Compile();
	//			return;
	//		}
	//		return;
	//	}
	//);
}

void CompileGUI::OnGUI()
{
	if (ImGui::Begin("Compile helper"))
	{
		ImGui::BeginDisabled(auto_compile);
		if (ImGui::Button("Manual compile##1ieughbdjey798ui223yehud"))
		{
			Compile();
		}
		ImGui::EndDisabled();
		ImGui::Checkbox("Auto compile##nghyu67384ofiejh748oie", &auto_compile);
	}
	ImGui::End();
}

void CompileGUI::Compile()
{
}

void CompileGUI::OnDestroy()
{
	//ResourceManager::EraseCallbackOnFileSystemEdit(callback);
}

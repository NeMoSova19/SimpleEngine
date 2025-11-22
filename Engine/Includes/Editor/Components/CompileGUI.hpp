#pragma once
#include <Engine/Core/Component.hpp>
#include <Engine/FileManager/DirectoryWatcher.hpp>
#include <Editor/Settings.hpp>

struct EDITOR_API CompileGUI : public virtual GraphicComponent {

	void Start() override;

	void OnGUI() override;

	void Compile();

	void OnDestroy() override;

	static inline bool auto_compile{ false };
	std::list<std::function<void(DirectoryWatcher::FileEventType, fs::path const&, fs::path const&)>>::iterator callback;

	EMPTYCLASSREGISTER(CompileGUI)
};
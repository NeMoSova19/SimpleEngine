#pragma once

struct SaveManager {
	static void Save();
	static void Load();

	static void TempSave();
	static void TempLoad();
};
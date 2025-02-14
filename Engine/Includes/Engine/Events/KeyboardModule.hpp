#pragma once
#include <Engine/Events/IEventKeyboard.hpp>
#include <Engine/Events/EventController.hpp>

struct KeyboardModule {

	static inline TextData textData;
	static inline KeysData keysData;
	static inline KeyData keyData;

	static void CallTextEntered(sf::Event::TextEvent e) 
	{
		textData.unicode = e.unicode;

		EventController::ExecuteAllHierarchy<IKeyboardTextEnterHandler>(
			[&](std::shared_ptr<IKeyboardTextEnterHandler> comp)
			{
				comp->OnTextEnter(textData);
			}
		);
	}
	static void CallKeyPressed(sf::Event::KeyEvent e) 
	{
		if (keysData.keys.contains(e.code)) return;
		keysData.keys.insert(e.code);

		keyData = e;

		EventController::ExecuteAllHierarchy<IKeyboardPressHandler>(
			[](std::shared_ptr<IKeyboardPressHandler> comp)
			{
				comp->OnKeyPress(keyData);
			}
		);

	}
	
	static void CallKeyReleased(sf::Event::KeyEvent e) 
	{
		keysData.keys.erase(e.code);
		keyData = e;

		EventController::ExecuteAllHierarchy<IKeyboardReleaseHandler>(
			[](std::shared_ptr<IKeyboardReleaseHandler> comp)
			{
				comp->OnKeyRelease(keyData);
			}
		);
	}
	
	static void UpdateLogic() {
		if (keysData.keys.empty()) return;

		EventController::ExecuteAllHierarchy<IKeyboardAnyKeysHandler>(
			[](std::shared_ptr<IKeyboardAnyKeysHandler> comp)
			{
				comp->OnAnyKeysPress(keysData);
			}
		);
	}
};
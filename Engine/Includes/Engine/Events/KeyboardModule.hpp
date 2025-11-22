#pragma once
#include <Engine/Events/IEventKeyboard.hpp>
#include <Engine/Events/EventController.hpp>
#include <Engine/Events/Delegate.hpp>

struct ENGINE_API KeyboardModule {

	static inline TextData textData;
	static inline KeysData keysData;
	static inline KeyData keyData;

	static bool IsKeyPressed(Keyboard::Key);

	static void CallTextEntered(Event::CharEvent e);

	static void CallKeyPressed(Event::KeyEvent e);
	
	static void CallKeyReleased(Event::KeyEvent e);
	
	static void UpdateLogic();

	static inline Delegate<void(KeyData)> onKeyPress;
	static inline Delegate<void(KeyData)> onKeyRelease;
	static inline Delegate<void(KeysData)> onAnyKeysPress;
	static inline Delegate<void(TextData)> onTextEnter;
};
#include <Engine/Events/KeyboardModule.hpp>

bool KeyboardModule::IsKeyPressed(Keyboard::Key key) {
	return keysData.keys.contains(key);
}

void KeyboardModule::CallTextEntered(Event::CharEvent e)
{
	textData.unicode = e.character;

	onTextEnter(textData);
}

void KeyboardModule::CallKeyPressed(Event::KeyEvent e)
{
	if (keysData.keys.contains(e.code)) return;
	keysData.keys.insert(e.code);
	
	switch (e.code)
	{
	case Keyboard::Key::Control:
		keyData.control = true;
		break;

	case Keyboard::Key::Shift:
		keyData.shift = true;
		break;

	case Keyboard::Key::LSystem:
	case Keyboard::Key::RSystem:
		keyData.system = true;
		break;

	case Keyboard::Key::Alt:
		keyData.alt = true;
		break;
	}

	keyData.code = e.code;

	onKeyPress(keyData);
}

void KeyboardModule::CallKeyReleased(Event::KeyEvent e)
{
	keysData.keys.erase(e.code);

	switch (e.code)
	{
	case Keyboard::Key::Control:
		keyData.control = false;
		break;

	case Keyboard::Key::Shift:
		keyData.shift = false;
		break;

	case Keyboard::Key::LSystem:
	case Keyboard::Key::RSystem:
		keyData.system = false;
		break;

	case Keyboard::Key::Alt:
		keyData.alt = false;
		break;
	}

	keyData.code = e.code;

	onKeyRelease(keyData);
}

void KeyboardModule::UpdateLogic() {
	if (keysData.keys.empty()) return;

	onAnyKeysPress(keysData);
}
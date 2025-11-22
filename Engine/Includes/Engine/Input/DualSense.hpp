#pragma once
#include <Engine/Events/Delegate.hpp>
#include <DualSenseWindows/Device.hpp>
#include <unordered_set>
#include <memory>
#include <vector>

enum class DualSenseButton : uint8_t {
	DPAD_LEFT,
	DPAD_DOWN,
	DPAD_RIGHT,
	DPAD_UP,
	SQUARE,
	CROSS,
	CIRCLE,
	TRIANGLE,

	LEFT_BUMPER,
	RIGHT_BUMPER,
	LEFT_TRIGGER,
	RIGHT_TRIGGER,
	SELECT,
	MENU,
	LEFT_STICK,
	RIGHT_STICK,

	PLAYSTATION_LOGO,
	PAD_BUTTON,
	MIC_BUTTON
};

struct ENGINE_API DualSenseManager {

	struct StickData {
		enum Side {
			Left,
			Right
		} side;
		float x{ 0 }, y{ 0 }; // -1..1
	};

	struct TriggerData {
		enum Side {
			Left,
			Right
		} side;

		float x{ 0 }; // 0..1
	};

	struct PadData {
		bool active_1{ false };
		bool active_2{ false };
		unsigned char id_1{ 0 }, id_2{ 0 };
		unsigned int x_1{ 0 }, y_1{ 0 };
		unsigned int x_2{ 0 }, y_2{ 0 };
	};

	struct ButtonData {
		DualSenseButton button;
	};

	struct ButtonsData {
		std::unordered_set<DualSenseButton> buttons;
	};

	static void Init();

	static void UpdateLogic();

	static void AddNewManually(const wchar_t* path);
	static void AddNewManually(DS5::DeviceEnumInfo const& dei);

	static void DeleteManually(const wchar_t* path);
	static void DeleteManually(DS5::DeviceEnumInfo const& dei);

	static bool IsDualSenseAndFill(const wchar_t* devicePath, DS5::DeviceEnumInfo* outInfo);

	static size_t GetCount();

	static std::shared_ptr<DS5::Device> GetDevice(size_t ind);

	static void Disconnect(std::shared_ptr<DS5::Device> device);

	static std::shared_ptr<DS5::Device> GetFirst();

	static inline Delegate<void(StickData)> onStick; //
	static inline Delegate<void(TriggerData)> onTrigger; //
	static inline Delegate<void(PadData)> onPad; //
	static inline Delegate<void(ButtonData)> onButtonPress; //
	static inline Delegate<void(ButtonData)> onButtonRelease; // 
	static inline Delegate<void(ButtonsData const&)> onAnyButtonPress; //

private:
	static inline ButtonsData buttonsData;
	static void Add(std::shared_ptr<DS5::Device>);
	static void Delete(std::vector<std::shared_ptr<DS5::Device>>::iterator);
	static void UpdateState(DualSenseButton button, bool state);
	static DS5::Result EnumDevices(void* ptrBuffer, unsigned int inArrLength, unsigned int* ptrLength, bool pointerToArray = true);

	static inline std::vector<std::shared_ptr<DS5::Device>> data;
};
#include <DualSenseWindows/Result.hpp>
#include <DualSenseWindows/State.hpp>
#include <Engine/Input/DualSense.hpp>
#include <Engine/Debug/Logger.hpp>
//#include <DualSenseWindows/IO.h>

#include <windows.h>
#include <hidsdi.h>



bool TestFuture(wchar_t const* devicePath)
{
	HANDLE deviceHandle = CreateFileW(devicePath, GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, FILE_FLAG_OVERLAPPED, NULL);
	if (!deviceHandle || (deviceHandle == INVALID_HANDLE_VALUE)) {
		return false;
	}
	std::list<int> kodesBT =  { 5, 8, 9,  32, 34, 128, 129, 130, 131,   240,    241, 242, 244, 245, 247 };
	std::list<int> kodesUSB = { 5, 9, 11, 32, 34,      129,      131, 133, 224, 241, 242,      245 };
	// Самые информативные (почти весь массив заполнен) до 34 включ.
	
	// BTHENUM\DEV_    143A9AFEF06A

	//for(auto& i : kodes)
	for (int i = 0; i < 255; i++)
	{
		unsigned char fBuffer[64];
		fBuffer[0] = i;
		if (!HidD_GetFeature(deviceHandle, fBuffer, 64)) {
			//Logger::LogInfo(" BT [0]={}: continue", i);
			continue;
		}

		std::string s;
		for (size_t i = 0; i < 64; ++i)
			s += std::format("{:02X} ", fBuffer[i]);

		Logger::LogInfo(" BT [0]={}: {}", i, s);
	}

	return true;
}

void DualSenseManager::Init() {
	DS5::DeviceEnumInfo infos[16];
	unsigned int controllersCount = 0;

	EnumDevices(infos, 16, &controllersCount);
	//Logger::LogInfo("Dualsense count {}", controllersCount);

	for (size_t i = 0; i < controllersCount; i++)
	{
		DS5::Result rv;
		auto device = std::make_shared<DS5::Device>(infos[i], rv);
	
		switch (rv)
		{
		case DS5::Result::OK:
			Add(device);
			break;
		case DS5::Result::E_UNKNOWN:
			//std::cout << "E_UNKNOWN\n";
			break;
		case DS5::Result::E_INSUFFICIENT_BUFFER:
			//std::cout << "E_INSUFFICIENT_BUFFER\n";
			break;
		case DS5::Result::E_EXTERNAL_WINAPI:
			//std::cout << "E_EXTERNAL_WINAPI\n";
			break;
		case DS5::Result::E_STACK_OVERFLOW:
			//std::cout << "E_STACK_OVERFLOW\n";
			break;
		case DS5::Result::E_INVALID_ARGS:
			//std::cout << "E_INVALID_ARGS\n";
			break;
		case DS5::Result::E_CURRENTLY_NOT_SUPPORTED:
			//std::cout << "E_CURRENTLY_NOT_SUPPORTED\n";
			break;
		case DS5::Result::E_DEVICE_REMOVED:
			//std::cout << "E_DEVICE_REMOVED\n";
			break;
		case DS5::Result::E_BT_COM:
			//std::cout << "E_BT_COM\n";
			break;
		default:
			break;
		}
	}
}


void DualSenseManager::UpdateLogic()
{
	DS5::InputState inState{};
	for (auto& dualsense : data) {
		auto res = dualsense->GetInputState(inState);
		if (res == DS5::Result::OK)
		{
			UpdateState(DualSenseButton::DPAD_LEFT, inState.buttonsAndDpad & DS5_ISTATE_DPAD_LEFT);
			UpdateState(DualSenseButton::DPAD_DOWN, inState.buttonsAndDpad & DS5_ISTATE_DPAD_DOWN);
			UpdateState(DualSenseButton::DPAD_RIGHT, inState.buttonsAndDpad & DS5_ISTATE_DPAD_RIGHT);
			UpdateState(DualSenseButton::DPAD_UP, inState.buttonsAndDpad & DS5_ISTATE_DPAD_UP);
			UpdateState(DualSenseButton::SQUARE, inState.buttonsAndDpad & DS5_ISTATE_BTX_SQUARE);
			UpdateState(DualSenseButton::CROSS, inState.buttonsAndDpad & DS5_ISTATE_BTX_CROSS);
			UpdateState(DualSenseButton::CIRCLE, inState.buttonsAndDpad & DS5_ISTATE_BTX_CIRCLE);
			UpdateState(DualSenseButton::TRIANGLE, inState.buttonsAndDpad & DS5_ISTATE_BTX_TRIANGLE);

			UpdateState(DualSenseButton::LEFT_BUMPER, inState.buttonsA & DS5_ISTATE_BTN_A_LEFT_BUMPER);
			UpdateState(DualSenseButton::RIGHT_BUMPER, inState.buttonsA & DS5_ISTATE_BTN_A_RIGHT_BUMPER);
			UpdateState(DualSenseButton::LEFT_TRIGGER, inState.buttonsA & DS5_ISTATE_BTN_A_LEFT_TRIGGER);
			UpdateState(DualSenseButton::RIGHT_TRIGGER, inState.buttonsA & DS5_ISTATE_BTN_A_RIGHT_TRIGGER);
			UpdateState(DualSenseButton::SELECT, inState.buttonsA & DS5_ISTATE_BTN_A_SELECT);
			UpdateState(DualSenseButton::MENU, inState.buttonsA & DS5_ISTATE_BTN_A_MENU);
			UpdateState(DualSenseButton::LEFT_STICK, inState.buttonsA & DS5_ISTATE_BTN_A_LEFT_STICK);
			UpdateState(DualSenseButton::RIGHT_STICK, inState.buttonsA & DS5_ISTATE_BTN_A_RIGHT_STICK);

			UpdateState(DualSenseButton::PLAYSTATION_LOGO, inState.buttonsB & DS5_ISTATE_BTN_B_PLAYSTATION_LOGO);
			UpdateState(DualSenseButton::PAD_BUTTON, inState.buttonsB & DS5_ISTATE_BTN_B_PAD_BUTTON);
			UpdateState(DualSenseButton::MIC_BUTTON, inState.buttonsB & DS5_ISTATE_BTN_B_MIC_BUTTON			);
		
			auto& th1 = inState.touchPoint1;
			auto& th2 = inState.touchPoint2;
			if (th1.down || th2.down) {
				PadData pd;
				pd.active_1 = th1.down;
				pd.active_2 = th2.down;
				pd.id_1 = th1.id;
				pd.id_2 = th2.id;
				pd.x_1 = th1.x;
				pd.y_1 = th1.y;
				pd.x_2 = th2.x;
				pd.y_2 = th2.y;
				onPad(pd);
			}

			if (inState.leftTrigger) onTrigger(TriggerData{ .side = TriggerData::Left, .x = inState.leftTrigger/255.f });
			if (inState.rightTrigger) onTrigger(TriggerData{ .side = TriggerData::Right, .x = inState.rightTrigger/255.f });

			if (abs(inState.leftStick.x) >= 5 || abs(inState.leftStick.y) >= 5) onStick(StickData{ .side = StickData::Left, .x = ((float)inState.leftStick.x+0.5f) / 127.f, .y = ((float)inState.leftStick.y + 0.5f) / 127.f });
			if (abs(inState.rightStick.x) >= 5 || abs(inState.rightStick.y) >= 5) onStick(StickData{ .side = StickData::Right, .x = ((float)inState.rightStick.x+0.5f) / 127.f, .y = ((float)inState.rightStick.y + 0.5f) / 127.f });
		}
	}
	if(!buttonsData.buttons.empty()) onAnyButtonPress(buttonsData);
}

void DualSenseManager::AddNewManually(const wchar_t* path) {

}
#include <chrono>
using namespace std::chrono_literals;

void DualSenseManager::AddNewManually(DS5::DeviceEnumInfo const& dei) {

	for (auto& u : data) {
		if ((*u) == dei) return;
	}
	//std::cout << "Created new\n";
	std::this_thread::sleep_for(50ms);
	DS5::Result rv;
	auto device = std::make_shared<DS5::Device>(dei, rv);
	
	switch (rv)
	{
	case DS5::Result::OK:
		Add(device);
		break;
	case DS5::Result::E_UNKNOWN:
		//std::cout << "E_UNKNOWN\n";
		break;
	case DS5::Result::E_INSUFFICIENT_BUFFER:
		//std::cout << "E_INSUFFICIENT_BUFFER\n";
		break;
	case DS5::Result::E_EXTERNAL_WINAPI:
		//std::cout << "E_EXTERNAL_WINAPI\n";
		break;
	case DS5::Result::E_STACK_OVERFLOW:
		//std::cout << "E_STACK_OVERFLOW\n";
		break;
	case DS5::Result::E_INVALID_ARGS:
		//std::cout << "E_INVALID_ARGS\n";
		break;
	case DS5::Result::E_CURRENTLY_NOT_SUPPORTED:
		//std::cout << "E_CURRENTLY_NOT_SUPPORTED\n";
		break;
	case DS5::Result::E_DEVICE_REMOVED:
		//std::cout << "E_DEVICE_REMOVED\n";
		break;
	case DS5::Result::E_BT_COM:
		//std::cout << "E_BT_COM\n";
		break;
	default:
		break;
	}
}

void DualSenseManager::DeleteManually(const wchar_t* path)
{
	for (size_t i = 0; i < data.size(); i++)
	{
		auto& u = data[i];
		if (wcscmp(u->GetPath(), path) == 0)
		{
			Delete(data.begin() + i);
			//data.erase(data.begin() + i);
			return;
		}
	}
}

void DualSenseManager::DeleteManually(DS5::DeviceEnumInfo const& dei)
{
}

size_t DualSenseManager::GetCount() {
	return data.size();
}

std::shared_ptr<DS5::Device> DualSenseManager::GetDevice(size_t ind) {
	if (ind >= data.size()) return nullptr;
	return data[ind];
}

void DualSenseManager::Disconnect(std::shared_ptr<DS5::Device> device)
{
	for (size_t i = 0; i < data.size(); i++)
	{
		if (data[i] == device) {
			device->Disconnect();
			//data.erase(data.begin() + i);
		}
	}
}

std::shared_ptr<DS5::Device> DualSenseManager::GetFirst() {
	for (auto& u : data) {
		return u;
	}
	return nullptr;
}

void DualSenseManager::Add(std::shared_ptr<DS5::Device> ds)
{
	std::string mac = ds->GetMacAddress();
	std::string mac_beauty;

	for (size_t i = 0; i < mac.size(); ++i)
		mac_beauty += (i>0?":":"") + std::format("{:02X}", static_cast<unsigned char>(mac[i]));

	//std::cout << "MAC: " << mac_beauty << '\n';

	if (!ds->IsBluetooth()) { // USB
		for (auto& u : data) {
			if (u->GetMacAddress() == mac && u->IsBluetooth()) {
				u->Disconnect();
				//std::cout << "BT disconnected, USB connected\n";
				break;
			}
		}
	}
	else {					// BT
		for (size_t i = 0; i < data.size(); i++)
		{
			auto& u = data[i];
			if (u->GetMacAddress() == mac && u->IsBluetooth())
			{
				data.erase(data.begin() + i);
				//std::cout << "duplicate BT removed\n";
				break;
			}
		}
		for (size_t i = 0; i < data.size(); i++)
		{
			auto& u = data[i];
			if (u->GetMacAddress() == mac && !u->IsBluetooth())
			{
				data.erase(data.begin() + i);
				//std::cout << "USB removed\n";
				break;
			}
		}
	}

	data.emplace_back(ds);
}

void DualSenseManager::Delete(std::vector<std::shared_ptr<DS5::Device>>::iterator it)
{
	std::string mac = (*it)->GetMacAddress();

	if (!(*it)->IsBluetooth()) { // USB
		for (auto& u : data) {
			if (u->GetMacAddress() == mac && u->IsBluetooth()) {
				u->Reconnect();
				//std::cout << "USB disconnected, BT connected\n";
				break;
			}
		}
	}
	else {					// BT

	}

	data.erase(it);
}

void DualSenseManager::UpdateState(DualSenseButton button, bool state)
{
	static bool contains = buttonsData.buttons.contains(button);
	if (contains && !state)
	{
		buttonsData.buttons.erase(button);
		onButtonRelease(ButtonData{ .button = button });
		return;
	}
	if (!contains && state)
	{
		buttonsData.buttons.insert(button);
		onButtonPress(ButtonData{ .button = button });
		return;
	}
}

#ifndef NOMINMAX
#define NOMINMAX
#endif // !NOMINMAX

#include <malloc.h>
#include <initguid.h>
#include <Hidclass.h>
#include <SetupAPI.h>


bool DualSenseManager::IsDualSenseAndFill(const wchar_t* devicePath, DS5::DeviceEnumInfo* outInfo) {
	if (!devicePath) return false;

	// Открываем устройство (делаем асинхронное открытие, чтобы не блокироваться)
	HANDLE deviceHandle = CreateFileW(
		devicePath,
		GENERIC_READ | GENERIC_WRITE,
		FILE_SHARE_READ | FILE_SHARE_WRITE,
		NULL,
		OPEN_EXISTING,
		FILE_FLAG_OVERLAPPED, // безопаснее для последующего async I/O
		NULL
	);

	if (deviceHandle == INVALID_HANDLE_VALUE || deviceHandle == NULL) {
		return false;
	}

	// Получаем атрибуты
	HIDD_ATTRIBUTES deviceAttributes;
	deviceAttributes.Size = sizeof(HIDD_ATTRIBUTES);
	if (!HidD_GetAttributes(deviceHandle, &deviceAttributes)) {
		CloseHandle(deviceHandle);
		return false;
	}

	// Проверяем VendorID (Sony) и ProductID (DualSense)
	// Здесь учитываем USB PID и Bluetooth PID (популярные значения)
	const unsigned int VID_SONY = 0x054C;
	const unsigned int PID_DS5_USB = 0x0CE6;  // USB PID (часто)
	const unsigned int PID_DS5_BT = 0x0DF2;  // Bluetooth PID (встречается)
	if (deviceAttributes.VendorID != VID_SONY ||
		(deviceAttributes.ProductID != PID_DS5_USB && deviceAttributes.ProductID != PID_DS5_BT)) {
		CloseHandle(deviceHandle);
		return false;
	}

	// Получаем preparsed data и caps
	PHIDP_PREPARSED_DATA ppd = nullptr;
	if (!HidD_GetPreparsedData(deviceHandle, &ppd) || ppd == nullptr) {
		CloseHandle(deviceHandle);
		return false;
	}

	HIDP_CAPS caps;
	if (HidP_GetCaps(ppd, &caps) != HIDP_STATUS_SUCCESS) {
		HidD_FreePreparsedData(ppd);
		CloseHandle(deviceHandle);
		return false;
	}

	// Проверяем ожидаемые длины входных репортов (64 для USB, 78 для BT)
	DS5::DeviceConnection conn;
	if (caps.InputReportByteLength == 64) {
		conn = DS5::DeviceConnection::USB;
	}
	else if (caps.InputReportByteLength == 78) {
		conn = DS5::DeviceConnection::BT;
	}
	else {
		// Не совпадает с ожидаемыми размерами DualSense
		HidD_FreePreparsedData(ppd);
		CloseHandle(deviceHandle);
		return false;
	}

	// Если нужно — заполняем структуру
	if (outInfo) {
		// Копируем путь (без overflow)
		wcscpy_s(outInfo->path, 260, devicePath);

		// Помечаем тип подключения
		outInfo->connection = conn;

		// Можно сбросить другие поля или инициализировать по необходимости
		//outInfo->_internal.connected = true; // или оставить как есть, по логике DS5
	}

	// Освобождаем ресурсы
	HidD_FreePreparsedData(ppd);
	CloseHandle(deviceHandle);

	return true;
}

DS5::Result DualSenseManager::EnumDevices(void* ptrBuffer, unsigned int inArrLength, unsigned int* requiredLength, bool pointerToArray) {
	// Check for invalid non expected buffer
	if (inArrLength && !ptrBuffer) {
		inArrLength = 0;
	}

	// Get all hid devices from devs
	HANDLE hidDiHandle = SetupDiGetClassDevs(&GUID_DEVINTERFACE_HID, NULL, NULL, DIGCF_DEVICEINTERFACE | DIGCF_PRESENT);
	if (!hidDiHandle || (hidDiHandle == INVALID_HANDLE_VALUE)) {
		return DS5::Result::E_EXTERNAL_WINAPI;
	}

	// Index into input array
	unsigned int inputArrIndex = 0;
	bool inputArrOverflow = false;

	// Enumerate over hid device
	DWORD devIndex = 0;
	SP_DEVINFO_DATA hidDiInfo;
	hidDiInfo.cbSize = sizeof(SP_DEVINFO_DATA);
	while (SetupDiEnumDeviceInfo(hidDiHandle, devIndex, &hidDiInfo)) {

		// Enumerate over all hid device interfaces
		DWORD ifIndex = 0;
		SP_DEVICE_INTERFACE_DATA ifDiInfo;
		ifDiInfo.cbSize = sizeof(SP_DEVICE_INTERFACE_DATA);
		while (SetupDiEnumDeviceInterfaces(hidDiHandle, &hidDiInfo, &GUID_DEVINTERFACE_HID, ifIndex, &ifDiInfo)) {

			// Query device path size
			DWORD requiredSize = 0;
			SetupDiGetDeviceInterfaceDetailW(hidDiHandle, &ifDiInfo, NULL, 0, &requiredSize, NULL);

			// Check size
			if (requiredSize > (260 * sizeof(wchar_t))) {
				SetupDiDestroyDeviceInfoList(hidDiHandle);
				return DS5::Result::E_EXTERNAL_WINAPI;
			}

			// Allocate memory for path on the stack
			SP_DEVICE_INTERFACE_DETAIL_DATA_W* devicePath = (SP_DEVICE_INTERFACE_DETAIL_DATA_W*)_malloca(requiredSize);
			if (!devicePath) {
				SetupDiDestroyDeviceInfoList(hidDiHandle);
				return DS5::Result::E_STACK_OVERFLOW;
			}

			// Get device path
			devicePath->cbSize = sizeof(SP_DEVICE_INTERFACE_DETAIL_DATA_W);
			SetupDiGetDeviceInterfaceDetailW(hidDiHandle, &ifDiInfo, devicePath, requiredSize, NULL, NULL);

			// Check if input array has space
			// Check if device is reachable
			HANDLE deviceHandle = CreateFileW(devicePath->DevicePath, GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, NULL, NULL);

			// Check if device is reachable
			if (deviceHandle && (deviceHandle != INVALID_HANDLE_VALUE)) {
				// Get vendor and product id
				unsigned int vendorId = 0;
				unsigned int productId = 0;
				HIDD_ATTRIBUTES deviceAttributes;
				if (HidD_GetAttributes(deviceHandle, &deviceAttributes)) {
					vendorId = deviceAttributes.VendorID;
					productId = deviceAttributes.ProductID;
				}

				// Check if ids match
				if (vendorId == 0x054C && productId == 0x0CE6) {
					// Get pointer to target
					DS5::DeviceEnumInfo* ptrInfo = nullptr;
					if (inputArrIndex < inArrLength) {
						if (pointerToArray) {
							ptrInfo = &(((DS5::DeviceEnumInfo*)ptrBuffer)[inputArrIndex]);
						}
						else {
							ptrInfo = (((DS5::DeviceEnumInfo**)ptrBuffer)[inputArrIndex]);
						}
					}

					// Copy path
					if (ptrInfo) {
						wcscpy_s(ptrInfo->path, 260, (const wchar_t*)devicePath->DevicePath);
					}

					// Get preparsed data
					PHIDP_PREPARSED_DATA ppd;
					if (HidD_GetPreparsedData(deviceHandle, &ppd)) {
						// Get device capcbilitys
						HIDP_CAPS deviceCaps;
						if (HidP_GetCaps(ppd, &deviceCaps) == HIDP_STATUS_SUCCESS) {
							// Check for device connection type
							if (ptrInfo) {
								// Check if controller matches USB specifications
								if (deviceCaps.InputReportByteLength == 64) {
									ptrInfo->connection = DS5::DeviceConnection::USB;

									// Device found and valid -> Inrement index
									inputArrIndex++;
								}
								// Check if controler matches BT specifications
								else if (deviceCaps.InputReportByteLength == 78) {
									ptrInfo->connection = DS5::DeviceConnection::BT;

									// Device found and valid -> Inrement index
									inputArrIndex++;
								}
							}
						}

						// Free preparsed data
						HidD_FreePreparsedData(ppd);
					}
				}

				// Close device
				CloseHandle(deviceHandle);
			}

			// Increment index
			ifIndex++;

			// Free device from stack
			_freea(devicePath);
		}

		// Increment index
		devIndex++;
	}

	// Close device enum list
	SetupDiDestroyDeviceInfoList(hidDiHandle);

	// Set required size if exists
	if (requiredLength) {
		*requiredLength = inputArrIndex;
	}

	// Check if array was suficient
	if (inputArrIndex <= inArrLength) {
		return DS5::Result::OK;
	}
	// Else return error
	else {
		return DS5::Result::E_INSUFFICIENT_BUFFER;
	}
}
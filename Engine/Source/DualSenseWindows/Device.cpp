#include <DualSenseWindows/Device.hpp>
#include <DualSenseWindows/State.hpp>
#include <Engine/Debug/Logger.hpp>
//#include <DualSenseWindows/IO.hpp>
#include "ComputeHash.hpp"
#include <Windows.h>

#include <initguid.h>
#include <Hidclass.h>
#include <SetupAPI.h>
#include <hidsdi.h>


void createHidOutputBuffer(unsigned char* hidOutBuffer, DS5::OutputState const* ptrOutputState); //

void processTrigger(DS5::TriggerEffect const* ptrEffect, unsigned char* buffer); //

void evaluateHidInputBuffer(unsigned char* hidInBuffer, DS5::InputState* ptrInputState); //

// Размер входного отчёта HID у DualSense; если неизвестен, используйте разумный буфер (например 64/128/512).
// Лучше узнать report size заранее (HidD_GetPreparsedData + HidP_GetCaps), но здесь мы принимаем 64.
constexpr size_t INPUT_REPORT_SIZE = 547;

// Контекст мониторинга для одного контроллера
struct MonitorContext {
	HANDLE hDevice{ 0 };               // Дескриптор (CreateFile)
	PTP_IO tpIo = nullptr;        // Threadpool IO
	DS5::DeviceConnection connection{ DS5::DeviceConnection::None };
	std::atomic_bool* freeze{nullptr};
	std::atomic_bool stopping{false};
	size_t cnt { 0 };

	MonitorContext(wchar_t const* path, DS5::DeviceConnection conn, std::atomic_bool* freeze, HANDLE handleForUSB = 0);

	~MonitorContext();
};

// Каждому асинхронному чтению соответствует этот объект
//struct IoRequest {
//	OVERLAPPED ov;
//	std::vector<unsigned char> buffer;
//	MonitorContext* ctx;
//
//	IoRequest(size_t size, MonitorContext* c) : buffer(size), ctx(c) {
//		ZeroMemory(&ov, sizeof(ov));
//	}
//};

std::string GetLastErrorAsString(DWORD errorMessageID)
{
	// Получаем код последней ошибки
	if (errorMessageID == 0)
		return std::string("Ошибок нет."); // Нет ошибки

	LPSTR messageBuffer = nullptr;

	// Форматируем системное сообщение об ошибке
	size_t size = FormatMessageA(
		FORMAT_MESSAGE_ALLOCATE_BUFFER |  // Выделяет память для строки
		FORMAT_MESSAGE_FROM_SYSTEM |      // Использует системные сообщения
		FORMAT_MESSAGE_IGNORE_INSERTS,    // Игнорирует вставки (%1 и т. д.)
		NULL,
		errorMessageID,
		MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), // Язык по умолчанию
		(LPSTR)&messageBuffer,
		0, NULL
	);

	// Копируем сообщение в std::string
	std::string message(messageBuffer, size);

	// Освобождаем память, выделенную FormatMessage
	LocalFree(messageBuffer);

	// Удаляем лишние переводы строк и пробелы
	while (!message.empty() && (message.back() == '\r' || message.back() == '\n' || message.back() == ' '))
		message.pop_back();

	return message;
}


bool IssueRead(MonitorContext* ctx) {
	if (ctx->stopping.load()) return false;

	static unsigned char hidBuffer[INPUT_REPORT_SIZE];
	OVERLAPPED ov = {};

	StartThreadpoolIo(ctx->tpIo);

	HidD_FlushQueue(ctx->hDevice);

	// Get input report length
	unsigned short inputReportLength = 0;
	if (ctx->connection == DS5::DeviceConnection::BT) {
		// The bluetooth input report is 78 Bytes long
		inputReportLength = 78;
		hidBuffer[0] = 0x31;
	}
	else {
		// The usb input report is 64 Bytes long
		inputReportLength = 64;
		hidBuffer[0] = 0x01;
	}

	BOOL success = ReadFile(ctx->hDevice, hidBuffer, inputReportLength, NULL, &ov);

	if (!success) {
		DWORD err = GetLastError();
		if (err != ERROR_IO_PENDING) {
			CancelThreadpoolIo(ctx->tpIo);
			Logger::LogErr("ReadFile immediate failure, Error: {}", GetLastErrorAsString(err));
			return false;
		}
	}

	return true;
}

VOID CALLBACK IoCallback(PTP_CALLBACK_INSTANCE /*Instance*/,
	PVOID Context,
	PVOID Overlapped,
	ULONG IoResult,
	ULONG_PTR NumberOfBytesTransferred,
	PTP_IO io)
{
	MonitorContext* ctx = static_cast<MonitorContext*>(Context);
	//IoRequest* req = CONTAINING_RECORD(Overlapped, IoRequest, ov);
	
	// Автоматическое удаление req в конце этого блока
	//std::unique_ptr<IoRequest> autoReq(req);

	if (ctx->stopping.load()) {
		return;
	}

	ctx->cnt++;

	if (IoResult == ERROR_SUCCESS && NumberOfBytesTransferred > 0) {
		Logger::LogDbg("Hi");
		// Данные пришли — помечаем устройство активным
		if (ctx->cnt > 10)
		{
			ctx->freeze->store(false);
		}

		if (!ctx->stopping.load()) {
			if (!IssueRead(ctx)) {
				//Logger::LogInfo("bye-bye");
				ctx->freeze->store(true);
				ctx->cnt = 100;
			}
		}
	}
	else {
		// Ошибка или устройство отключено
		ctx->freeze->store(true);
		ctx->cnt = 100;
	}
}

MonitorContext::MonitorContext(wchar_t const* path, DS5::DeviceConnection conn, std::atomic_bool* freeze, HANDLE handleForUSB)
{
	Logger::LogDbg("StartMonitor");

	this->hDevice = CreateFileW(path, GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, FILE_FLAG_OVERLAPPED, NULL);

	this->connection = conn;
	this->freeze = freeze;

	this->tpIo = CreateThreadpoolIo(this->hDevice, IoCallback, this, nullptr);
	if (!this->tpIo) {
		Logger::LogErr("CreateThreadpoolIo failed, Error: {}", GetLastErrorAsString(GetLastError()));
		throw std::exception("CreateThreadpoolIo failed");
		return;
	}

	if (!IssueRead(this)) {
		CloseThreadpoolIo(this->tpIo);
		throw std::exception("IssueRead failed");
		return;
	}
}

MonitorContext::~MonitorContext()
{
	Logger::LogDbg("StopMonitor");

	this->stopping.store(true);

	CancelIoEx(this->hDevice, nullptr);

	WaitForThreadpoolIoCallbacks(this->tpIo, TRUE);

	CloseThreadpoolIo(this->tpIo);
	this->tpIo = nullptr;

	if(connection == DS5::DeviceConnection::BT) CloseHandle(this->hDevice);
}


namespace DS5 {

	Device::Device(DeviceEnumInfo const& info, Result &rv) {
		rv = Init(info);
	}

	Device::~Device() {
		if (connected) {
			if (deviceHandle) {
				// Send zero output report to disable all onging outputs
				OutputState os;
				ZeroMemory(&os, sizeof(OutputState));
				
				os.leftTriggerEffect.effectType = TriggerEffectType::NoResitance;
				os.rightTriggerEffect.effectType = TriggerEffectType::NoResitance;
				os.disableLeds = true;

				SetOutputState__(os);

				CloseHandle(deviceHandle);
				deviceHandle = NULL;
			}

			// Unset bool
			connected = false;

			// Unset string
			devicePath[0] = 0x0;
		}
	}


	bool Device::IsConnected() const {
		return connected;
	}

	wchar_t const* Device::GetPath() const {
		return devicePath;
	}

	std::string Device::GetMacAddress() const {
		return macAddress;
	}

	bool Device::IsBluetooth() const {
		return connection == DS5::DeviceConnection::BT;
	}

	void Device::Disconnect() {
		//StopMonitor(ctx);
		if (connected) {
			if (deviceHandle) {
				// Send zero output report to disable all onging outputs
				OutputState os;
				ZeroMemory(&os, sizeof(OutputState));
				os.leftTriggerEffect.effectType = TriggerEffectType::NoResitance;
				os.rightTriggerEffect.effectType = TriggerEffectType::NoResitance;
				os.disableLeds = true;

				SetOutputState__(os);

				// Close handle
				CloseHandle(deviceHandle);
				deviceHandle = NULL;
			}

			// Unset bool
			connected = false;

			// Unset string
			//devicePath[0] = 0x0;
		}
	}

	Result Device::Reconnect()
	{
		return Reconnect__();
	}

	Result Device::Init(DeviceEnumInfo const& info) {
		//return initDeviceContext(&info, (DeviceContext*)this);
		
		// Check len
		if (wcslen(info.path) == 0) {
			return DS5::Result::E_INVALID_ARGS;
		}

		// Connect to device
		HANDLE deviceHandle_ = CreateFileW(info.path, GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, FILE_FLAG_OVERLAPPED, NULL);
		if (!deviceHandle_ || (deviceHandle_ == INVALID_HANDLE_VALUE)) {
			return DS5::Result::E_DEVICE_REMOVED;
		}

		// Write to conext
		connected = true;
		connection = info.connection;
		deviceHandle = deviceHandle_;
		wcscpy_s(devicePath, 260, info.path);

		if (connection == DS5::DeviceConnection::BT) {
			// Start BT by reading feature report 5
			unsigned char fBuffer[64];
			fBuffer[0] = 0x05;
			if (!HidD_GetFeature(deviceHandle, fBuffer, 64)) {
				return DS5::Result::E_BT_COM;
			}
		}

		unsigned char fBuffer[64];
		fBuffer[0] = 0x9;
		if (!HidD_GetFeature(deviceHandle, fBuffer, 64)) {
			return DS5::Result::E_BT_COM;
		}

		macAddress = std::string(
			std::reverse_iterator<const unsigned char*>(fBuffer + 7),
			std::reverse_iterator<const unsigned char*>(fBuffer + 1)
		);

		return DS5::Result::OK;
	}

	Result Device::GetInputState(InputState& state) {
		//return getDeviceInputState((DeviceContext*)this, &state);
		if (freeze.load()) {
			return Result::FREEZE;
		}
		if (freezeNow == true) {
			freezeNow = false;
			monitoring.reset();
			Reconnect__();
		}

		// Check for connection
		if (!connected) {
			return Result::DISCONNECTED;
		}

		// Get the most recent package
		HidD_FlushQueue(deviceHandle);

		// Get input report length
		unsigned short inputReportLength = 0;
		if (connection == DS5::DeviceConnection::BT) {
			// The bluetooth input report is 78 Bytes long
			inputReportLength = 78;
			hidBuffer[0] = 0x31;
		}
		else {
			// The usb input report is 64 Bytes long
			inputReportLength = 64;
			hidBuffer[0] = 0x01;
		}

		OVERLAPPED ov = {};
		ov.hEvent = CreateEvent(NULL, TRUE, FALSE, NULL);
		BOOL success = ReadFile(deviceHandle, hidBuffer, inputReportLength, NULL, &ov);

		if (!success && GetLastError() == ERROR_IO_PENDING) {
			DWORD wait = WaitForSingleObject(ov.hEvent, 100); // таймаут 100 мс
			if (wait == WAIT_TIMEOUT) {
				CancelIo(deviceHandle);  // отменяем зависший ReadFile
				// Close handle and set error state
				CloseHandle(ov.hEvent);
				Freeze();

				// Return error
				return DS5::Result::E_DEVICE_REMOVED;
			}
			else {
				DWORD bytesRead = 0;
				if (GetOverlappedResult(deviceHandle, &ov, &bytesRead, FALSE)) {
					// ok
				}
				else {
					// Close handle and set error state
					CloseHandle(ov.hEvent);
					Freeze();

					// Return error
					return DS5::Result::E_DEVICE_REMOVED;
				}
			}
			CloseHandle(ov.hEvent);
		}
		else if (!success) {
			// Close handle and set error state
			CloseHandle(ov.hEvent);
			Freeze();

			// Return error
			return DS5::Result::E_DEVICE_REMOVED;
		}
		
		// Evaluete input buffer
		if (connection == DS5::DeviceConnection::BT) {
			// Call bluetooth evaluator if connection is qual to BT
			evaluateHidInputBuffer(&hidBuffer[2], &state);
		}
		else {
			// Else it is USB so call its evaluator
			evaluateHidInputBuffer(&hidBuffer[1], &state);
		}

		// Return ok
		return DS5::Result::OK;
	}

	Result Device::SetOutputState(OutputState const& state) {
		//setDeviceOutputState((DeviceContext*)this, &state);
		if (freeze.load()) {
			return Result::FREEZE;
		}
		if (freezeNow == true) {
			freezeNow = false;
			monitoring.reset();
			Reconnect__();
		}

		// Check for connection
		if (!connected) {
			return Result::DISCONNECTED;
		}

		// Get otuput report length
		unsigned short outputReportLength = 0;
		if (connection == DS5::DeviceConnection::BT) {
			// The bluetooth input report is 547 Bytes long
			outputReportLength = 547;
		}
		else {
			// The usb input report is 48 Bytes long
			outputReportLength = 48;
		}

		// Cleat all input data
		ZeroMemory(hidBuffer, outputReportLength);

		// Build output buffer
		if (connection == DS5::DeviceConnection::BT) {
			//return DS5_E_CURRENTLY_NOT_SUPPORTED;
			// Report type
			hidBuffer[0x00] = 0x31;
			hidBuffer[0x01] = 0x02;
			createHidOutputBuffer(&hidBuffer[2], &state);
			
			// Hash
			const UINT32 crcChecksum = DS5::ComputeHash(hidBuffer, 74);

			hidBuffer[0x4A] = (unsigned char)((crcChecksum & 0x000000FF) >> 0UL);
			hidBuffer[0x4B] = (unsigned char)((crcChecksum & 0x0000FF00) >> 8UL);
			hidBuffer[0x4C] = (unsigned char)((crcChecksum & 0x00FF0000) >> 16UL);
			hidBuffer[0x4D] = (unsigned char)((crcChecksum & 0xFF000000) >> 24UL);

		}
		else {
			// Report type
			hidBuffer[0x00] = 0x02;

			// Else it is USB so call its evaluator
			createHidOutputBuffer(&hidBuffer[1], &state);
		}

		OVERLAPPED ovWrite = {};
		ovWrite.hEvent = CreateEvent(NULL, TRUE, FALSE, NULL);

		BOOL ok = WriteFile(deviceHandle, hidBuffer, outputReportLength, NULL, &ovWrite);
		if (!ok && GetLastError() == ERROR_IO_PENDING) {
			DWORD res = WaitForSingleObject(ovWrite.hEvent, 100);
			if (res == WAIT_TIMEOUT) {
				CancelIo(deviceHandle);

				// Close handle and set error state
				CloseHandle(ovWrite.hEvent);
				Freeze();

				// Return error
				return DS5::Result::E_DEVICE_REMOVED;
			}
			else {
				DWORD bytesWritten = 0;
				if (GetOverlappedResult(deviceHandle, &ovWrite, &bytesWritten, FALSE)) {
					// ok
				}
				else {
					// Close handle and set error state
					CloseHandle(ovWrite.hEvent);
					Freeze();

					// Return error
					return DS5::Result::E_DEVICE_REMOVED;
				}
			}
		}
		else if (!ok) {
			// Close handle and set error state
			CloseHandle(ovWrite.hEvent);
			Freeze();

			// Return error
			return DS5::Result::E_DEVICE_REMOVED;
		}


		// OK 
		return DS5::Result::OK;
	}

	void Device::Freeze() {
		if (connection == DS5::DeviceConnection::BT) {
			freeze.store(true);
			freezeNow = true;
			monitoring = std::make_unique<MonitorContext>(devicePath, connection, &freeze, deviceHandle);
		}
		else {
			connected = false;
		}
		//CloseHandle(deviceHandle);
		//deviceHandle = NULL;
		//connected = false;
	}

	Result Device::SetOutputState__(OutputState const& state) {
		if (freeze.load()) {
			return Result::FREEZE;
		}
		if (freezeNow == true) {
			freezeNow = false;
			monitoring.reset();
		}

		// Check for connection
		if (!connected) {
			return DS5::Result::E_DEVICE_REMOVED;
		}

		// Get otuput report length
		unsigned short outputReportLength = 0;
		if (connection == DS5::DeviceConnection::BT) {
			// The bluetooth input report is 547 Bytes long
			outputReportLength = 547;
		}
		else {
			// The usb input report is 48 Bytes long
			outputReportLength = 48;
		}

		// Clear all input data
		ZeroMemory(hidBuffer, outputReportLength);

		// Build output buffer
		if (connection == DS5::DeviceConnection::BT) {
			//return DS5_E_CURRENTLY_NOT_SUPPORTED;
			// Report type
			hidBuffer[0x00] = 0x31;
			hidBuffer[0x01] = 0x02;
			createHidOutputBuffer(&hidBuffer[2], &state);

			// Hash
			const UINT32 crcChecksum = DS5::ComputeHash(hidBuffer, 74);

			hidBuffer[0x4A] = (unsigned char)((crcChecksum & 0x000000FF) >> 0UL);
			hidBuffer[0x4B] = (unsigned char)((crcChecksum & 0x0000FF00) >> 8UL);
			hidBuffer[0x4C] = (unsigned char)((crcChecksum & 0x00FF0000) >> 16UL);
			hidBuffer[0x4D] = (unsigned char)((crcChecksum & 0xFF000000) >> 24UL);

		}
		else {
			// Report type
			hidBuffer[0x00] = 0x02;

			// Else it is USB so call its evaluator
			createHidOutputBuffer(&hidBuffer[1], &state);
		}

		OVERLAPPED ovWrite = {};
		ovWrite.hEvent = CreateEvent(NULL, TRUE, FALSE, NULL);

		BOOL ok = WriteFile(deviceHandle, hidBuffer, outputReportLength, NULL, &ovWrite);
		if (!ok && GetLastError() == ERROR_IO_PENDING) {
			DWORD res = WaitForSingleObject(ovWrite.hEvent, 100);
			if (res == WAIT_TIMEOUT) {
				CancelIo(deviceHandle);

				// Close handle and set error state
				CloseHandle(ovWrite.hEvent);

				// Return error
				return DS5::Result::E_DEVICE_REMOVED;
			}
			else {
				DWORD bytesWritten = 0;
				if (GetOverlappedResult(deviceHandle, &ovWrite, &bytesWritten, FALSE)) {
					// ok
				}
				else {
					// Close handle and set error state
					CloseHandle(ovWrite.hEvent);

					// Return error
					return DS5::Result::E_DEVICE_REMOVED;
				}
			}
		}
		else if (!ok) {
			// Close handle and set error state
			CloseHandle(ovWrite.hEvent);

			// Return error
			return DS5::Result::E_DEVICE_REMOVED;
		}

		// OK 
		return DS5::Result::OK;
	}

	bool Device::operator == (DeviceEnumInfo const& dei) const {
		return wcscmp(this->devicePath, dei.path) == 0 && this->connection == dei.connection;
	}

	Result Device::Reconnect__()
	{
		if (deviceHandle)
		{
			CloseHandle(deviceHandle);
			deviceHandle = NULL;
		}

		deviceHandle = CreateFileW(devicePath, GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, FILE_FLAG_OVERLAPPED, NULL);
		if (!deviceHandle || (deviceHandle == INVALID_HANDLE_VALUE)) {
			return DS5::Result::E_DEVICE_REMOVED;
		}

		connected = true;

		if (connection == DS5::DeviceConnection::BT) {
			unsigned char fBuffer[64];
			fBuffer[0] = 0x05;
			if (!HidD_GetFeature(deviceHandle, fBuffer, 64)) {
				return DS5::Result::E_BT_COM;
			}
		}

		return DS5::Result::OK;
	}
}


void createHidOutputBuffer(unsigned char* hidOutBuffer, DS5::OutputState const* ptrOutputState) {
	// Feature mask
	hidOutBuffer[0x00] = 0xFF;
	hidOutBuffer[0x01] = 0xF7;

	// Rumbel motors
	hidOutBuffer[0x02] = ptrOutputState->rightRumble;
	hidOutBuffer[0x03] = ptrOutputState->leftRumble;

	// Mic led
	hidOutBuffer[0x08] = (unsigned char)ptrOutputState->microphoneLed;

	// Player led
	hidOutBuffer[0x2B] = ptrOutputState->playerLeds.bitmask;
	if (ptrOutputState->playerLeds.playerLedFade) {
		hidOutBuffer[0x2B] &= ~(0x20);
	}
	else {
		hidOutBuffer[0x2B] |= 0x20;
	}

	// Player led brightness
	hidOutBuffer[0x26] = 0x03;
	hidOutBuffer[0x29] = ptrOutputState->disableLeds ? 0x01 : 0x2;
	hidOutBuffer[0x2A] = ptrOutputState->playerLeds.brightness;

	// Lightbar
	hidOutBuffer[0x2C] = ptrOutputState->lightbar.r;
	hidOutBuffer[0x2D] = ptrOutputState->lightbar.g;
	hidOutBuffer[0x2E] = ptrOutputState->lightbar.b;

	// Adaptive Triggers
	processTrigger(&ptrOutputState->leftTriggerEffect, &hidOutBuffer[0x15]);
	processTrigger(&ptrOutputState->rightTriggerEffect, &hidOutBuffer[0x0A]);
}

void processTrigger(DS5::TriggerEffect const* ptrEffect, unsigned char* buffer) {
	// Switch on effect
	switch (ptrEffect->effectType) {
		// Continious
	case DS5::TriggerEffectType::ContinuousResitance:
		// Mode
		buffer[0x00] = 0x01;
		// Parameters
		buffer[0x01] = ptrEffect->Continuous.startPosition;
		buffer[0x02] = ptrEffect->Continuous.force;

		break;

		// Section
	case DS5::TriggerEffectType::SectionResitance:
		// Mode
		buffer[0x00] = 0x02;
		// Parameters
		buffer[0x01] = ptrEffect->Continuous.startPosition;
		buffer[0x02] = ptrEffect->Continuous.force;

		break;

		// EffectEx
	case DS5::TriggerEffectType::EffectEx:
		// Mode
		buffer[0x00] = 0x02 | 0x20 | 0x04;
		// Parameters
		buffer[0x01] = 0xFF - ptrEffect->EffectEx.startPosition;
		// Keep flag
		if (ptrEffect->EffectEx.keepEffect) {
			buffer[0x02] = 0x02;
		}
		// Forces
		buffer[0x04] = ptrEffect->EffectEx.beginForce;
		buffer[0x05] = ptrEffect->EffectEx.middleForce;
		buffer[0x06] = ptrEffect->EffectEx.endForce;
		// Frequency
		buffer[0x09] = std::max(1, ptrEffect->EffectEx.frequency / 2);

		break;

		// Calibrate
	case DS5::TriggerEffectType::Calibrate:
		// Mode 
		buffer[0x00] = 0xFC;

		break;

		// No resistance / default
	case DS5::TriggerEffectType::NoResitance:
		__fallthrough;
	default:
		// All zero
		buffer[0x00] = 0x00;
		buffer[0x01] = 0x00;
		buffer[0x02] = 0x00;

		break;
	}
}

void evaluateHidInputBuffer(unsigned char* hidInBuffer, DS5::InputState* ptrInputState) {
	// Convert sticks to signed range
	ptrInputState->leftStick.x = (char)(((short)(hidInBuffer[0x00] - 128)));
	ptrInputState->leftStick.y = (char)(((short)(hidInBuffer[0x01] - 127)) * -1);
	ptrInputState->rightStick.x = (char)(((short)(hidInBuffer[0x02] - 128)));
	ptrInputState->rightStick.y = (char)(((short)(hidInBuffer[0x03] - 127)) * -1);

	// Convert trigger to unsigned range
	ptrInputState->leftTrigger = hidInBuffer[0x04];
	ptrInputState->rightTrigger = hidInBuffer[0x05];

	// Buttons
	ptrInputState->buttonsAndDpad = hidInBuffer[0x07] & 0xF0;
	ptrInputState->buttonsA = hidInBuffer[0x08];
	ptrInputState->buttonsB = hidInBuffer[0x09];

	// Dpad
	switch (hidInBuffer[0x07] & 0x0F) {
		// Up
	case 0x0:
		ptrInputState->buttonsAndDpad |= DS5_ISTATE_DPAD_UP;
		break;
		// Down
	case 0x4:
		ptrInputState->buttonsAndDpad |= DS5_ISTATE_DPAD_DOWN;
		break;
		// Left
	case 0x6:
		ptrInputState->buttonsAndDpad |= DS5_ISTATE_DPAD_LEFT;
		break;
		// Right
	case 0x2:
		ptrInputState->buttonsAndDpad |= DS5_ISTATE_DPAD_RIGHT;
		break;
		// Left Down
	case 0x5:
		ptrInputState->buttonsAndDpad |= DS5_ISTATE_DPAD_LEFT | DS5_ISTATE_DPAD_DOWN;
		break;
		// Left Up
	case 0x7:
		ptrInputState->buttonsAndDpad |= DS5_ISTATE_DPAD_LEFT | DS5_ISTATE_DPAD_UP;
		break;
		// Right Up
	case 0x1:
		ptrInputState->buttonsAndDpad |= DS5_ISTATE_DPAD_RIGHT | DS5_ISTATE_DPAD_UP;
		break;
		// Right Down
	case 0x3:
		ptrInputState->buttonsAndDpad |= DS5_ISTATE_DPAD_RIGHT | DS5_ISTATE_DPAD_DOWN;
		break;
	}

	// Copy accelerometer readings
	memcpy(&ptrInputState->accelerometer, &hidInBuffer[0x0F], 2 * 3);

	//TEMP: Copy gyro data (no processing currently done!)
	memcpy(&ptrInputState->gyroscope, &hidInBuffer[0x15], 2 * 3);

	// Evaluate touch state 1
	UINT32 touchpad1Raw = *(UINT32*)(&hidInBuffer[0x20]);
	ptrInputState->touchPoint1.y = (touchpad1Raw & 0xFFF00000) >> 20;
	ptrInputState->touchPoint1.x = (touchpad1Raw & 0x000FFF00) >> 8;
	ptrInputState->touchPoint1.down = (touchpad1Raw & (1 << 7)) == 0;
	ptrInputState->touchPoint1.id = (touchpad1Raw & 127);

	// Evaluate touch state 2
	UINT32 touchpad2Raw = *(UINT32*)(&hidInBuffer[0x24]);
	ptrInputState->touchPoint2.y = (touchpad2Raw & 0xFFF00000) >> 20;
	ptrInputState->touchPoint2.x = (touchpad2Raw & 0x000FFF00) >> 8;
	ptrInputState->touchPoint2.down = (touchpad2Raw & (1 << 7)) == 0;
	ptrInputState->touchPoint2.id = (touchpad2Raw & 127);

	// Evaluate headphone input
	ptrInputState->headPhoneConnected = hidInBuffer[0x35] & 0x01;

	// Trigger force feedback
	ptrInputState->leftTriggerFeedback = hidInBuffer[0x2A];
	ptrInputState->rightTriggerFeedback = hidInBuffer[0x29];

	// Battery
	ptrInputState->battery.chargin = (hidInBuffer[0x35] & 0x08);
	ptrInputState->battery.fullyCharged = (hidInBuffer[0x36] & 0x20);
	ptrInputState->battery.level = ((hidInBuffer[0x34] & 0x0F) * 100) / 8;
}
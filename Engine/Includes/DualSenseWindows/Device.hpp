#pragma once
#include <DualSenseWindows/DeviceEnumInfo.hpp>
#include <DualSenseWindows/Result.hpp>
#include <DualSenseWindows/State.hpp>
#include <iostream>
#include <memory>

struct MonitorContext;

namespace DS5 {

	struct Device
	{
	public:
		Device() = default;
		Device(DeviceEnumInfo const& info, Result &rv);
		~Device();

		bool IsConnected() const;
		wchar_t const* GetPath() const;
		std::string GetMacAddress() const;
		bool IsBluetooth() const;

		void Disconnect();

		Result Reconnect();
		
		Result Init(DeviceEnumInfo const& info);

		Result GetInputState(InputState& state);

		Result SetOutputState(OutputState const& state);

		bool operator == (DeviceEnumInfo const& dei) const;

	private:

		void Freeze();
		Result SetOutputState__(OutputState const& state);
		Result Reconnect__();

		std::string macAddress;

		bool freezeNow{ false };
		bool connected{ false };
		std::atomic_bool freeze{ false };
		
		wchar_t devicePath[260]{};
		void* deviceHandle{ nullptr };
		unsigned char hidBuffer[547]{};
		DeviceConnection connection{ DeviceConnection::None };
		
		std::unique_ptr<MonitorContext> monitoring{ nullptr };
	};
}
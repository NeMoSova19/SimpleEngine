#pragma once
#include <DualSenseWindows/DeviceConnection.hpp>

namespace DS5 {

	struct DeviceEnumInfo
	{
		wchar_t path[260];
		DeviceConnection connection;
	};

}
#pragma once

namespace DS5 {

	enum class DeviceConnection : unsigned char
	{
		None = 0b00,
		USB = 0b01,
		BT = 0b10,
	};

}
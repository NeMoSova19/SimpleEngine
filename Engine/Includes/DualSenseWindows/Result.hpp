#pragma once

#define DS5_SUCCESS(expr) ((expr) == DS5::Result::OK)
#define DS5_FAILED(expr) ((expr) != DS5::Result::OK)

namespace DS5
{

	enum class Result : unsigned int {
		OK = 0,

		E_UNKNOWN = 1,

		E_INSUFFICIENT_BUFFER = 2,

		E_EXTERNAL_WINAPI = 3,

		E_STACK_OVERFLOW = 4,

		E_INVALID_ARGS = 5,

		E_CURRENTLY_NOT_SUPPORTED = 6,

		E_DEVICE_REMOVED = 7,

		E_BT_COM = 8,

		FREEZE = 9,

		DISCONNECTED = 10
	};

}
#pragma once

#include <Engine/System/StackTrace.hpp>

struct Exception : std::exception
{
public:
	Exception() : std::exception() {}
	Exception(const char* msg) : std::exception(msg) {}
	virtual ~Exception() = default;

	const std::vector<boost::stacktrace::frame>& GetStackTrace() const {
		return vStackTrace;
	}

private:
	std::vector<boost::stacktrace::frame> vStackTrace{::GetStackTrace(1)};
};


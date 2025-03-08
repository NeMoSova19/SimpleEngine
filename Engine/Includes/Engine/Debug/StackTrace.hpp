#pragma once
#include <boost/stacktrace.hpp>

extern std::vector<boost::stacktrace::frame> GetStackTrace(size_t start);

extern std::string StackTraceToString(std::vector<boost::stacktrace::frame> const& stackTrace);

extern std::string GetStackTraceString(size_t start, size_t end = (size_t)-1);

extern std::string GetStackTraceLastPlaceString(size_t place = 0);
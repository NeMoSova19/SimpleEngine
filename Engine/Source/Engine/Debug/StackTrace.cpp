#include <Engine/Debug/StackTrace.hpp>
#include <format>

std::vector<boost::stacktrace::frame> GetStackTrace(size_t start)
{
	boost::stacktrace::stacktrace stackTrace{ 3 + start, (size_t)-1 };
	auto vStackTrace = stackTrace.as_vector();
	for (size_t i = 0; i < vStackTrace.size(); i++)
	{
		if (vStackTrace[i].name() == "invoke_main") {
			vStackTrace.resize(i);
			break;
		}
	}
	return vStackTrace;
}

std::string StackTraceToString(std::vector<boost::stacktrace::frame> const& stackTrace)
{
	std::string ret;
	for (size_t i = 0; i < stackTrace.size(); i++)
	{
		const auto& u = stackTrace[i];
		ret += std::format("\t{:>4}# {} at {} : {}", i, u.name(), u.source_file(), u.source_line());
		if (i + 1 != stackTrace.size()) ret += '\n';
	}
	return ret;
}

std::string GetStackTraceString(size_t start, size_t end)
{
	boost::stacktrace::stacktrace stackTrace{ 3 + start, end };
	std::string ret;

	if (!stackTrace.empty() && stackTrace[0].name() != "invoke_main") {
		for (size_t i = 0; i < stackTrace.size(); i++)
		{
			const auto& u = stackTrace[i];
			if (u.name().empty()) continue;

#ifdef DEBUG
			if (u.source_file().empty()) continue;
			if (u.source_line() == 0) continue;
#endif
			

			ret += std::format("\t{:>4}# {} at {} : {}", i, u.name(), u.source_file(), u.source_line());

			if (i + 1 < stackTrace.size() && stackTrace[i + 1].name() == "invoke_main") {
				break;
			}
			ret += '\n';
		}
	}
	return ret;
}

std::string GetStackTraceLastPlaceString(size_t place)
{
	boost::stacktrace::stacktrace stackTrace{ 3 + place, 1 };
	std::string ret;

	if (!stackTrace.empty() && stackTrace[0].name() != "invoke_main") {
		const auto& u = stackTrace[0];
		ret = std::format("{} at {} : {}", u.name(), u.source_file(), u.source_line());

	}
	return ret;
}

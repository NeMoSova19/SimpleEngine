#pragma once
#include <string>
#include <vector>
#include <Statistics/Settings.hpp>

class Proc_Info
{
public:
	STATISTICS_API static const std::string& Name();
	STATISTICS_API static const std::string& NameWithExtension();
	STATISTICS_API static const std::string& FullName();
	STATISTICS_API static const std::vector<std::string>& Args();

	STATISTICS_API static const std::wstring& WName();
	STATISTICS_API static const std::wstring& WNameWithExtension();
	STATISTICS_API static const std::wstring& WFullName();
	STATISTICS_API static const std::vector<std::wstring>& WArgs();

	STATISTICS_API static const size_t& PID();

private:
	static inline std::string m_full_name_ext;
	static inline std::string m_name_ext;
	static inline std::string m_name;

	static inline std::wstring m_w_full_name_ext;
	static inline std::wstring m_w_name_ext;
	static inline std::wstring m_w_name;
};


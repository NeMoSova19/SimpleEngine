#pragma once
#include <string>
#include <vector>

#ifndef STATISTICS_DLL

#ifdef STATISTICS_EXPORTS
#define STATISTICS_DLL __declspec(dllexport)

#else								 
#define STATISTICS_DLL __declspec(dllimport)
#endif

#endif

class Proc_Info
{
public:
	STATISTICS_DLL static const std::string& Name();
	STATISTICS_DLL static const std::string& NameWithExtension();
	STATISTICS_DLL static const std::string& FullName();
	STATISTICS_DLL static const std::vector<std::string>& Args();

	STATISTICS_DLL static const std::wstring& WName();
	STATISTICS_DLL static const std::wstring& WNameWithExtension();
	STATISTICS_DLL static const std::wstring& WFullName();
	STATISTICS_DLL static const std::vector<std::wstring>& WArgs();

	STATISTICS_DLL static const size_t& PID();

private:
	static inline std::string m_full_name_ext;
	static inline std::string m_name_ext;
	static inline std::string m_name;

	static inline std::wstring m_w_full_name_ext;
	static inline std::wstring m_w_name_ext;
	static inline std::wstring m_w_name;
};


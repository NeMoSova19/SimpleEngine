#pragma once
#include <bitset>

#ifndef STATISTICS_DLL

#ifdef STATISTICS_EXPORTS
#define STATISTICS_DLL __declspec(dllexport)

#else								 
#define STATISTICS_DLL __declspec(dllimport)
#endif

#endif

class IO_Info
{
public:
    using IObytes = size_t;
    using PDH_COUNTER = void*;
    using PDH_HQUERY = void*;
    
    STATISTICS_DLL static IObytes BytesRead();
    STATISTICS_DLL static IObytes BytesWritten();

private:
    static void TryUpdate(size_t pos);

    static inline PDH_HQUERY      cpuQuery { nullptr };
    static inline std::bitset<2>  needUpdateMask { 0b11 };

    static inline struct _2
    {
        PDH_COUNTER io_read{ 0 };
        PDH_COUNTER io_write{ 0 };
    } m_pdh_counters{};

    STATISTICS_DLL static inline struct _
    {
        _();
        ~_();
    } __init_class__;
};
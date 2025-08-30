#pragma once

#ifndef STATISTICS_DLL

#ifdef STATISTICS_EXPORTS
#define STATISTICS_DLL __declspec(dllexport)

#else								 
#define STATISTICS_DLL __declspec(dllimport)
#endif

#endif

class RAM_Info
{
public:
    using RAMbytes = size_t;
    using PDH_COUNTER = void*;
    using PDH_HQUERY = void*;

    STATISTICS_DLL static RAMbytes TotalBytes();
    STATISTICS_DLL static RAMbytes BytesFreeAll();
    STATISTICS_DLL static RAMbytes BytesUsageAll();
    STATISTICS_DLL static RAMbytes BytesUsageByProc();

private:
    static void TryUpdate(size_t pos);

    static inline PDH_HQUERY    cpuQuery{ nullptr };
    static inline PDH_COUNTER   ram_proc_usage{ 0 };

    STATISTICS_DLL static inline struct _
    {
        _();
        ~_();
    } __init_class__;
};
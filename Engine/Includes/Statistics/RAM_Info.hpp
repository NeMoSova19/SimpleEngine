#pragma once
#include <Statistics/Settings.hpp>

class RAM_Info
{
public:
    using RAMbytes = size_t;
    using PDH_COUNTER = void*;
    using PDH_HQUERY = void*;

    STATISTICS_API static RAMbytes TotalBytes();
    STATISTICS_API static RAMbytes BytesFreeAll();
    STATISTICS_API static RAMbytes BytesUsageAll();
    STATISTICS_API static RAMbytes BytesUsageByProc();

private:
    static void TryUpdate(size_t pos);

    static inline PDH_HQUERY    cpuQuery{ nullptr };
    static inline PDH_COUNTER   ram_proc_usage{ 0 };

    STATISTICS_API static inline struct _
    {
        _();
        ~_();
    } __init_class__;
};
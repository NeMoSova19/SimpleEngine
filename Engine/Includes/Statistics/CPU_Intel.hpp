#pragma once
#include <string>
#include <vector>
#include <bitset>

#ifndef STATISTICS_DLL

#ifdef STATISTICS_EXPORTS
#define STATISTICS_DLL __declspec(dllexport)

#else								 
#define STATISTICS_DLL __declspec(dllimport)
#endif

#endif

class CPU_Intel
{
public:
    using CPUname = std::string;
    using CPUcount = uint32_t;      // [0..)
    using CPUmask = uint64_t;

    using CPUtemp = int32_t;        // (..)
    using CPUfreq = uint32_t;       // [0..)
    using CPUload = uint16_t;       // [0..100]
    using CPUenergy = uint16_t;     // [0..100]
    using CPUenergyJoules = double;
    using CPUms = uint16_t;         // [0..)

    template<class T>
    using vector = std::vector<T>;

    using CPUmaskArray = vector<CPUmask>;

    using PDH_COUNTER = void*;
    using PDH_HQUERY = void*;

public:
    // ------------> STATIC <------------                   // status
    STATISTICS_DLL static const CPUname&   Name();                         //   ok
    STATISTICS_DLL static const CPUname&   Vendor();                       //   ok
    STATISTICS_DLL static const CPUcount&  NumberOfThreads();              //   ok
    STATISTICS_DLL static const CPUcount&  NumberOfCores();                //   ok
                                                        
    // ---------> For Processor <--------               
    STATISTICS_DLL static CPUtemp   OverallTemperature();                  //   ok
    STATISTICS_DLL static CPUfreq   OverallFrequency();                    //   ok
    STATISTICS_DLL static CPUload   OverallLoad();                         //   ok but maybe more than 100
    //STATISTICS_DLL static CPUload   OverallProcessLoad();                //   
    STATISTICS_DLL static CPUenergy PackageEnergy();                       //   ok
    STATISTICS_DLL static CPUenergy IAcoresEnergy();                       //   ok
                                                        
    // -----------> For Core <-----------               
    STATISTICS_DLL static const vector<CPUtemp>&   CoreTemperature();      //   ok
    STATISTICS_DLL static const vector<CPUfreq>&   CoreFrequency();        //   ok
    STATISTICS_DLL static const vector<CPUload>&   CoreLoad();             //   
    //STATISTICS_DLL static const vector<CPUload>&   CoreProcessLoad();    //   


private:
    static inline struct _1
    {
        CPUname         name{};                     // CPU name
        CPUname         vendor{};                   // CPU vendor
        CPUcount        logicalCoreCount{ 0 };      // number of threads
        CPUcount        physicalCoreCount{ 0 };     // number of cores
        CPUmaskArray    physicalCoreMasks{};        // mask of cores
        //std::bitset<2> needUpdateMask{ 0b11 };
        PDH_HQUERY      cpuQuery{ nullptr };
    } m_static_data{};

    static inline struct _2
    {                                           
        PDH_COUNTER cpu_load{ 0 };
    } m_pdh_counters{};

private:
    //static void TryUpdate(size_t pos);

    STATISTICS_DLL static inline struct _
    {
        _();
        ~_();
    } __init_class__;
};
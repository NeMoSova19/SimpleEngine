#pragma once
#include <string>
#include <vector>
#include <bitset>
#include <Statistics/Settings.hpp>

#pragma warning(push)
#pragma warning(disable : 4251)

class STATISTICS_API CPU_Intel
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
    static const CPUname&   Name();                         //   ok
    static const CPUname&   Vendor();                       //   ok
    static const CPUcount&  NumberOfThreads();              //   ok
    static const CPUcount&  NumberOfCores();                //   ok
                                                        
    // ---------> For Processor <--------               
    static CPUtemp   OverallTemperature();                  //   ok
    static CPUfreq   OverallFrequency();                    //   ok
    static CPUload   OverallLoad();                         //   ok but maybe more than 100
    //STATISTICS_API static CPUload   OverallProcessLoad();                //   
    static CPUenergy PackageEnergy();                       //   ok 
    static CPUenergy IAcoresEnergy();                       //   ok
                                                        
    // -----------> For Core <-----------               
    static const vector<CPUtemp>&   CoreTemperature();      //   ok
    static const vector<CPUfreq>&   CoreFrequency();        //   ok
    static const vector<CPUload>&   CoreLoad();             //   
    //STATISTICS_API static const vector<CPUload>&   CoreProcessLoad();    //   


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

    static inline struct _
    {
        _();
        ~_();
    } __init_class__;
};

#pragma warning(pop)
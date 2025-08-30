#pragma once
#include <Statistics/GPU_Info.hpp>
#include <Statistics/utils/nvml.h>

class GPU_Nvidia : public IGPU
{
public:
    GPU_Nvidia();

    ~GPU_Nvidia();

    IGPUmemory GetCurrentMemoryUsed() override;

    IGPUtemp GetCurrentTemperature() override;

    IGPUpercent GetCurrentUsed() override;

    IGPUpower GetCurrentPower() override;

    nvmlDevice_t device;
};


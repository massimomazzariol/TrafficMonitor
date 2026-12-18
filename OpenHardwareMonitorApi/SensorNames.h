#pragma once
//Names of the LibreHardwareMonitorLib sensors this DLL looks for, and the rules built on them.
//When LHM renames a sensor, this is the only file to change.

namespace OpenHardwareMonitorApi
{
    using namespace System;

    ref class SensorNames abstract sealed
    {
    public:
        //Preferred sensor per device; when missing, the average of all temperature sensors is used
        literal String^ CPU_TEMPERATURE = L"Core Average";
        literal String^ GPU_CORE = L"GPU Core";             //GPU temperature and GPU load
        literal String^ CPU_TOTAL_LOAD = L"CPU Total";
        literal String^ DISK_TOTAL_ACTIVITY = L"Total Activity";
        literal String^ CPU_BUS_SPEED = L"Bus Speed";       //a clock sensor, but not a core frequency

        //Dedicated video memory, used to pick the main GPU
        literal String^ GPU_MEMORY_TOTAL = L"GPU Memory Total";
        literal String^ GPU_D3D_DEDICATED_MEMORY_TOTAL = L"D3D Dedicated Memory Total";

        //LHM reports these as Temperature sensors, but they are thresholds or offsets, not readings:
        //NVMe "Warning/Critical Temperature", DIMM "Thermal Sensor ... Limit" and "Temperature Sensor Resolution",
        //Intel "Distance to TjMax"
        static initonly array<String^>^ NOT_A_TEMPERATURE = gcnew array<String^>{
            L"Warning", L"Critical", L"Limit", L"Resolution", L"Distance to TjMax"
        };

        static bool IsRealTemperature(String^ sensor_name)
        {
            for each (String ^ part in NOT_A_TEMPERATURE)
            {
                if (sensor_name->Contains(part))
                    return false;
            }
            return true;
        }
    };

    //Added to the dedicated memory (MB) of each GPU: breaks ties in the old Nvidia > AMD > other order
    constexpr double GPU_TIEBREAK_NVIDIA = 0.3;
    constexpr double GPU_TIEBREAK_AMD = 0.2;
    constexpr double GPU_TIEBREAK_OTHER = 0.1;

    //Devices with the same name are listed as "name", "name #1", "name #2", ...
    constexpr wchar_t DUPLICATE_NAME_SEPARATOR[] = L" #";
}

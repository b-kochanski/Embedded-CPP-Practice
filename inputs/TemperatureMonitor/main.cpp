#include "TemperatureMonitor.h"
#include <iostream>

const char* getNameByStatus(TemperatureStatus status)
{
    switch (status)
    {
        case TemperatureStatus::WARNING:
            return "WARNING";
        case TemperatureStatus::SENSOR_ERROR:
            return "SENSOR_ERROR";
        case TemperatureStatus::NORMAL:
            return "NORMAL";
        case TemperatureStatus::CRITICAL:
            return "CRITICAL";

        default:
            return "NONE";
    }
}

void testTemperatureMonitor()
{
	TemperatureMonitor monitor;
    for (int temp : {85, 92, 100, 115, 95, 80})
    {
        monitor.Update(temp);
        std::cout << "[READ] " << temp << " Status: " << getNameByStatus(monitor.GetStatus())
                  << " Max: " << monitor.GetMaxTemperature()
                  << " Average: " << monitor.GetAverageTemperature() << '\n';
    }

    for (int invalid : {-41, 151, 200})
	{
        monitor.Update(invalid);
		std::cout << "[READ] " << invalid << " Status: " << getNameByStatus(monitor.GetStatus())
                  << " Max: " << monitor.GetMaxTemperature()
                  << " Average: " << monitor.GetAverageTemperature() << '\n';
	}

    if (!monitor.IsSensorFaulty() || monitor.GetAverageTemperature() != 96.4 || monitor.GetMaxTemperature() != 115)
	{
		std::cout << "[FAIL] Sensor fault detection or temperature history failed\n";
        return;
	}
	
	std::cout << "[SENSOR RECOVERY] \n";

    monitor.Update(-40);
    if (monitor.IsSensorFaulty() || monitor.GetStatus() != TemperatureStatus::NORMAL)
	{
		std::cout << "[FAIL] Sensor failed to recover after a valid reading\n";
        return;
	}
	
    std::cout << "[PASS] Nice \n";
}

int main()
{
    testTemperatureMonitor();
}

#pragma once

#include <array>
#include <cstddef>

enum class TemperatureStatus
{
    NORMAL,
    WARNING,
    CRITICAL,
    SENSOR_ERROR
};

class TemperatureMonitor
{
public:
    void Update(int temperature);
    TemperatureStatus GetStatus() const;
    double GetAverageTemperature() const;
    int GetMaxTemperature() const;
    bool IsSensorFaulty() const;

private:
    static constexpr int FaultLimit = 3;
    std::array<int, 5> m_LastTemperatures = {};
    std::size_t m_NextIndex = 0;
    std::size_t m_Count = 0;
    int m_MaxTemperature = 0;
    int m_FaultyChecks = 0;
};

#include "TemperatureMonitor.h"

double TemperatureMonitor::GetAverageTemperature() const // Probably can be better
{
    if (m_Count == 0)
        return 0.0;

    double sum = 0.0;
    for (std::size_t i = 0; i < m_Count; ++i)
        sum += m_LastTemperatures[i];

    return sum / m_Count;
}

TemperatureStatus TemperatureMonitor::GetStatus() const
{
    if (m_Count == 0 || m_FaultyChecks != 0)
        return TemperatureStatus::SENSOR_ERROR;

    const auto last = m_NextIndex == 0 ? m_LastTemperatures.size() - 1 : m_NextIndex - 1; // Reading from a Ring-Buffer Temperature
    const int temp = m_LastTemperatures[last];
    if (temp >= 110)
        return TemperatureStatus::CRITICAL;
    if (temp >= 90)
        return TemperatureStatus::WARNING;
    return TemperatureStatus::NORMAL;
}

void TemperatureMonitor::Update(int temperature)
{
    if (temperature < -40 || temperature > 150)
    {
        if (m_FaultyChecks < FaultLimit)
            ++m_FaultyChecks;
        return;
    }

    m_FaultyChecks = 0;
    if (m_Count == 0 || temperature > m_MaxTemperature)
        m_MaxTemperature = temperature;

    m_LastTemperatures[m_NextIndex] = temperature; // Ring Buffer
    m_NextIndex = (m_NextIndex + 1) % m_LastTemperatures.size(); // Ring Buffer
    if (m_Count < m_LastTemperatures.size())
        ++m_Count;
}

int TemperatureMonitor::GetMaxTemperature() const
{
    return m_MaxTemperature;
}

bool TemperatureMonitor::IsSensorFaulty() const
{
    return m_FaultyChecks >= FaultLimit;
}

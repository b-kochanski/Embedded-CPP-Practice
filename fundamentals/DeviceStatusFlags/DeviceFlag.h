#pragma once

#include <cstdint>

enum class DeviceFlag : uint8_t
{
    POWER = 0,
    FAN = 1,
    ERROR = 2,
    OVERHEAT = 3
};

class DeviceStatus
{
public:
    void SetFlag(DeviceFlag flag);
    void ClearFlag(DeviceFlag flag);
    void ToggleFlag(DeviceFlag flag);

    bool IsFlagSet(DeviceFlag flag) const;
    uint8_t GetStatus() const;

    void Reset();

private:
    uint8_t m_Status = 0;
};

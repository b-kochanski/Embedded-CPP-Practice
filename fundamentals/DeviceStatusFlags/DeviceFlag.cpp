#include "DeviceFlag.h"

void DeviceStatus::SetFlag(DeviceFlag flag)
{
	m_Status |= (1 << static_cast<uint8_t>(flag));
}

void DeviceStatus::ClearFlag(DeviceFlag flag)
{
	m_Status &= ~(1 << static_cast<uint8_t>(flag));
}

void DeviceStatus::ToggleFlag(DeviceFlag flag)
{
	m_Status ^= (1 << static_cast<uint8_t>(flag));
}

bool DeviceStatus::IsFlagSet(DeviceFlag flag) const
{
	return (m_Status & (1 << static_cast<uint8_t>(flag))) != 0;
}

uint8_t DeviceStatus::GetStatus() const
{
    return m_Status;
}

void DeviceStatus::Reset()
{
	m_Status = 0;
}

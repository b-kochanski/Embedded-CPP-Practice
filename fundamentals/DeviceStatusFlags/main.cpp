#include <iostream>
#include <bitset>

#include "DeviceFlag.h"

void printStatus(const DeviceStatus& device, const char* operation)
{
    std::cout << "[ " << operation << " ]\n";
    std::cout << "Status:   " << static_cast<int>(device.GetStatus()) << '\n';
    std::cout << "Binary:   " << std::bitset<8>(device.GetStatus()) << '\n';

    std::cout << "POWER:    " << device.IsFlagSet(DeviceFlag::POWER) << '\n';
    std::cout << "FAN:      " << device.IsFlagSet(DeviceFlag::FAN) << '\n';
    std::cout << "ERROR:    " << device.IsFlagSet(DeviceFlag::ERROR) << '\n';
    std::cout << "OVERHEAT: " << device.IsFlagSet(DeviceFlag::OVERHEAT) << '\n';
    std::cout << "------------------------\n";
}

void testDevice()
{
    DeviceStatus device;

    printStatus(device, "Initial");

    device.SetFlag(DeviceFlag::POWER);
    printStatus(device, "Set Power");

    device.SetFlag(DeviceFlag::FAN);
    printStatus(device, "Set Fan");

    device.SetFlag(DeviceFlag::ERROR);
    printStatus(device, "Set Error");

    device.ClearFlag(DeviceFlag::FAN);
    printStatus(device, "Clear Fan");

    device.ToggleFlag(DeviceFlag::OVERHEAT);
    printStatus(device, "Toggle Overheat");

    device.ToggleFlag(DeviceFlag::ERROR);
    printStatus(device, "Toggle Error");

    device.Reset();
    printStatus(device, "Reset");
}

int main()
{
    testDevice();
}

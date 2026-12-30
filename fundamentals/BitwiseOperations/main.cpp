#include <iostream>
#include <bitset>

void testBitwise()
{
    uint8_t status = 0b10100110; // Start with 166

    //  Bit         7   6   5   4   3   2   1   0
    //  Value      128  64  32  16  8   4   2   1
    //  Status      1   0   1   0   0   1   1   0
    //  Value:  128 + 32 + 4 + 2 = 166

    std::cout << "Status Value: " << int32_t(status) << " Binary: " << std::bitset<8>(status) << "\n";
    status |= (1 << 4); // Turn on 4th bit 166 + 16 = 182 and now its: 1011 0110
    std::cout << "Status Value: " << int32_t(status) << " Binary: " << std::bitset<8>(status) << "\n";

    status &= ~(1 << 7); // Turn off bit 7 182 - 128 = 54
    std::cout << "Status Value: " << int32_t(status) << " Binary: " << std::bitset<8>(status) << "\n";

    status ^= (1 << 1); // Toggle Bit 1 - was so we have to -> 54 - 2 = 52
    std::cout << "Status Value: " << int32_t(status) << " Binary: " << std::bitset<8>(status) << "\n";

    if ((status & (1 << 5)) != 0) // Check if 5th bit is set and print information about it
    {
        std::cout << "Bit 5 - Set" << "\n";
    }
    else
    {
        std::cout << "Bit 5 - Not Set" << "\n";
    }

    status |= 0b1001; // Add bit number 0 and 3 it wasn't active so the value gona be 52 + 1 + 8 = 61
    std::cout << "Status Value: " << int32_t(status) << " Binary: " << std::bitset<8>(status) << "\n";
}

int main()
{
    testBitwise();
}

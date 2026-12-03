#include "bit_utils.h"
#include <stdio.h>

// Set a particular bit to 1
uint32_t set_bit(uint32_t reg, unsigned int pos)
{
    if (pos >= 32)
        return reg;

    return reg | (UINT32_C(1) << pos);
}

// Clear a particular bit to 0
uint32_t clear_bit(uint32_t reg, unsigned int pos)
{
    if (pos >= 32)
        return reg;

    return reg & ~(UINT32_C(1) << pos);
}

// Toggle a particular bit
uint32_t toggle_bit(uint32_t reg, unsigned int pos)
{
    if (pos >= 32)
        return reg;

    return reg ^ (UINT32_C(1) << pos);
}

// Check whether a bit is set
bool check_bit(uint32_t reg, unsigned int pos)
{
    if (pos >= 32)
        return false;

    return (reg >> pos) & 1u;
}

// Count the number of set bits
unsigned int count_set_bits(uint32_t reg)
{
    unsigned int count = 0;

    for (int i = 31; i >= 0; i--)
    {
        if ((reg >> i) & 1u)
        {
            count++;
        }
    }

    return count;
}

// Extract a group of bits
uint32_t extract_field(uint32_t reg,
                       unsigned int start,
                       unsigned int width)
{
    // Validate field boundaries
    if (start >= 32 || width == 0 ||
        width > 32 - start)
    {
        return 0;
    }

    uint32_t mask;

    // Avoid shifting by 32
    if (width == 32)
    {
        mask = UINT32_MAX;
    }
    else
    {
        mask = (UINT32_C(1) << width) - 1u;
    }

    return (reg >> start) & mask;
}

// Replace a group of bits
uint32_t replace_field(uint32_t reg,
                       unsigned int start,
                       unsigned int width,
                       uint32_t value)
{
    // Validate field boundaries
    if (start >= 32 || width == 0 ||
        width > 32 - start)
    {
        return reg;
    }

    uint32_t mask;

    if (width == 32)
    {
        mask = UINT32_MAX;
    }
    else
    {
        mask = (UINT32_C(1) << width) - 1u;
    }

    // Reject values that cannot fit
    if (value > mask)
    {
        return reg;
    }

    // Clear the target field
    reg &= ~(mask << start);

    // Insert the new value
    reg |= (value << start);

    return reg;
}

// Print all 32 bits
void print_binary(uint32_t reg)
{
    for (int i = 31; i >= 0; i--)
    {
        printf("%u", (unsigned int)((reg >> i) & 1u));
    }

    printf("\n");
}
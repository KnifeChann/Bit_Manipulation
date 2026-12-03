#include "bit_utils.h"
#include <stdio.h>
#include <inttypes.h>

int main(void)
{
    uint32_t CTRL = 0;

    printf("Initial register: ");
    print_binary(CTRL);

    // Enable device
    CTRL = set_bit(CTRL, 0);

    // Enable reset
    CTRL = set_bit(CTRL, 1);

    // Enable power
    CTRL = set_bit(CTRL, 5);

    // Set bits 2-4 to mode 5
    CTRL = replace_field(CTRL, 2, 3, 5);

    // Disable reset
    CTRL = clear_bit(CTRL, 1);

    // Toggle interrupt bit
    CTRL = toggle_bit(CTRL, 6);

    printf("\n===== CONTROL REGISTER =====\n");

    printf("Enable: %d\n", check_bit(CTRL, 0));

    printf("Mode: %" PRIu32 "\n",
           extract_field(CTRL, 2, 3));

    printf("Set bits: %u\n",
           count_set_bits(CTRL));

    printf("Register: %" PRIu32 "\n", CTRL);

    printf("Binary: ");
    print_binary(CTRL);

    return 0;
}
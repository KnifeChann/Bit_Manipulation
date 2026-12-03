#include "bit_utils.h"
#include <assert.h>
#include <stdio.h>

int main(void)
{
    // Test set_bit
    assert(set_bit(10, 2) == 14);
    assert(set_bit(0, 0) == 1);
    assert(set_bit(0, 31) == UINT32_C(2147483648));
    assert(set_bit(10, 32) == 10);

    printf("set_bit: PASSED\n");

    // Test clear_bit
    assert(clear_bit(15, 2) == 11);
    assert(clear_bit(0, 5) == 0);
    assert(clear_bit(10, 32) == 10);
    assert(clear_bit(UINT32_MAX, 31) ==
           UINT32_C(2147483647));

    printf("clear_bit: PASSED\n");

    // Test toggle_bit
    assert(toggle_bit(10, 1) == 8);
    assert(toggle_bit(0, 0) == 1);
    assert(toggle_bit(10, 32) == 10);
    assert(toggle_bit(toggle_bit(10, 3), 3) == 10);

    printf("toggle_bit: PASSED\n");

    // Test check_bit
    assert(check_bit(10, 3) == true);
    assert(check_bit(10, 2) == false);
    assert(check_bit(10, 32) == false);
    assert(check_bit(UINT32_MAX, 31) == true);

    printf("check_bit: PASSED\n");

    // Test count_set_bits
    assert(count_set_bits(181) == 5);
    assert(count_set_bits(0) == 0);
    assert(count_set_bits(UINT32_MAX) == 32);

    printf("count_set_bits: PASSED\n");

    // Test extract_field
    assert(extract_field(182, 2, 3) == 5);
    assert(extract_field(255, 4, 4) == 15);
    assert(extract_field(10, 0, 2) == 2);
    assert(extract_field(10, 32, 1) == 0);
    assert(extract_field(10, 0, 0) == 0);
    assert(extract_field(10, 31, 2) == 0);
    assert(extract_field(UINT32_MAX, 0, 32)
           == UINT32_MAX);

    printf("extract_field: PASSED\n");

    // Test replace_field
    assert(replace_field(182, 2, 3, 2) == 170);
    assert(replace_field(255, 2, 3, 0) == 227);
    assert(replace_field(0, 2, 3, 7) == 28);

    // Invalid inputs
    assert(replace_field(182, 2, 3, 8) == 182);
    assert(replace_field(10, 32, 1, 1) == 10);
    assert(replace_field(10, 0, 0, 1) == 10);
    assert(replace_field(10, 31, 2, 1) == 10);

    // Replace entire register
    assert(replace_field(0, 0, 32, UINT32_MAX)
           == UINT32_MAX);

    printf("replace_field: PASSED\n");

    // Test complete register simulation
    uint32_t CTRL = 0;

    CTRL = set_bit(CTRL, 0);
    CTRL = set_bit(CTRL, 1);
    CTRL = set_bit(CTRL, 5);
    CTRL = replace_field(CTRL, 2, 3, 5);
    CTRL = clear_bit(CTRL, 1);
    CTRL = toggle_bit(CTRL, 6);

    assert(CTRL == 117);
    assert(count_set_bits(CTRL) == 5);
    assert(extract_field(CTRL, 2, 3) == 5);

    printf("Register simulation: PASSED\n");

    // Visually verify binary output
    printf("\nExpected: 00000000000000000000000000001010\n");
    printf("Actual:   ");
    print_binary(10);

    printf("\nAll assertions passed!\n");

    return 0;
}
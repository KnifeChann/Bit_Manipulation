#ifndef BIT_UTILS_H
#define BIT_UTILS_H

#include <stdint.h>
#include <stdbool.h>

uint32_t set_bit(uint32_t reg, unsigned int pos);

uint32_t clear_bit(uint32_t reg, unsigned int pos);

uint32_t toggle_bit(uint32_t reg, unsigned int pos);

bool check_bit(uint32_t reg, unsigned int pos);

unsigned int count_set_bits(uint32_t reg);

uint32_t extract_field(uint32_t reg,
                       unsigned int start,
                       unsigned int width);

uint32_t replace_field(uint32_t reg,
                       unsigned int start,
                       unsigned int width,
                       uint32_t value);

void print_binary(uint32_t reg);

#endif
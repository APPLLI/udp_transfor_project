#ifndef CHECKSUM_H
#define CHECKSUM_H

#include <stdint.h>

uint16_t checksum_calc(const uint8_t *data, int len);

#endif

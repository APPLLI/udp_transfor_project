#ifndef BYTEORDER_H
#define BYTEORDER_H

#include <stdint.h>

uint16_t htons_local(uint16_t x);
uint32_t htonl_local(uint32_t x);
uint16_t ntohs_local(uint16_t x);
uint32_t ntohl_local(uint32_t x);

#endif

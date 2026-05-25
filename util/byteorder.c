#include "byteorder.h"

uint16_t htons_local(uint16_t x) {
    return ((x & 0xFF) << 8) | ((x >> 8) & 0xFF);
}

uint32_t htonl_local(uint32_t x) {
    return ((x & 0xFF) << 24) |
           ((x & 0xFF00) << 8) |
           ((x & 0xFF0000) >> 8) |
           ((x >> 24) & 0xFF);
}

uint16_t ntohs_local(uint16_t x) {
    return htons_local(x);
}

uint32_t ntohl_local(uint32_t x) {
    return htonl_local(x);
}

#include "checksum.h"

uint16_t checksum_calc(const uint8_t *data, int len) {
    uint32_t sum = 0;
    
    while (len > 1) {
        sum += *((const uint16_t *)data);
        data += 2;
        len -= 2;
    }
    
    if (len == 1) {
        sum += *data;
    }
    
    sum = (sum >> 16) + (sum & 0xFFFF);
    sum += (sum >> 16);
    
    return (uint16_t)(~sum);
}

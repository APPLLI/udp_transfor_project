#ifndef UDP_H
#define UDP_H

#include <stdint.h>

struct udp_hdr {
    uint16_t src_port;
    uint16_t dst_port;
    uint16_t length;
    uint16_t checksum;
} __attribute__((packed));

void udp_handle(const uint8_t *data, int len, const uint8_t *src_ip);
void udp_send(uint32_t dst_ip, uint16_t dst_port, const uint8_t *payload, int payload_len);

#endif

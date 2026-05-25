#ifndef ETH_H
#define ETH_H

#include <stdint.h>

#define ETH_ALEN 6
#define ETH_HLEN 14

#define ETH_TYPE_IP   0x0800
#define ETH_TYPE_ARP  0x0806

struct eth_hdr {
    uint8_t  dst_mac[ETH_ALEN];
    uint8_t  src_mac[ETH_ALEN];
    uint16_t type;
} __attribute__((packed));

void eth_handle(const uint8_t *data, int len);
void eth_send(const uint8_t *dst_mac, uint16_t type, const uint8_t *payload, int payload_len);
const uint8_t *eth_get_local_mac(void);

#endif

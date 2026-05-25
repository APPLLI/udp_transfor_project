#ifndef ARP_H
#define ARP_H

#include <stdint.h>

#define ARP_HTYPE_ETHERNET 1
#define ARP_PTYPE_IP       0x0800
#define ARP_OP_REQUEST     1
#define ARP_OP_REPLY       2

struct arp_hdr {
    uint16_t htype;
    uint16_t ptype;
    uint8_t  hlen;
    uint8_t  plen;
    uint16_t oper;
    uint8_t  sha[6];
    uint8_t  spa[4];
    uint8_t  tha[6];
    uint8_t  tpa[4];
} __attribute__((packed));

void arp_init(void);
void arp_handle(const uint8_t *data, int len);
void arp_send_request(uint32_t dst_ip);
const uint8_t *arp_lookup(uint32_t ip);

#endif

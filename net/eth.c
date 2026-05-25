#include "eth.h"
#include "arp.h"
#include "ip.h"
#include "raw_socket.h"
#include "config.h"
#include <string.h>
#include <stdio.h>

static uint8_t local_mac[ETH_ALEN] = LOCAL_MAC_ADDR;

const uint8_t *eth_get_local_mac(void) {
    return local_mac;
}

void eth_handle(const uint8_t *data, int len) {
    if (len < ETH_HLEN) {
        return;
    }

    const struct eth_hdr *hdr = (const struct eth_hdr *)data;
    const uint8_t *payload = data + ETH_HLEN;
    int payload_len = len - ETH_HLEN;

    uint16_t type = (hdr->type >> 8) | (hdr->type << 8);

    if (memcmp(hdr->dst_mac, local_mac, ETH_ALEN) != 0 &&
        memcmp(hdr->dst_mac, "\xff\xff\xff\xff\xff\xff", ETH_ALEN) != 0) {
        return;
    }

    switch (type) {
        case ETH_TYPE_ARP:
            arp_handle(payload, payload_len);
            break;
        case ETH_TYPE_IP:
            ip_handle(payload, payload_len);
            break;
        default:
            break;
    }
}

void eth_send(const uint8_t *dst_mac, uint16_t type, const uint8_t *payload, int payload_len) {
    uint8_t buffer[MTU];
    struct eth_hdr *hdr = (struct eth_hdr *)buffer;

    memcpy(hdr->dst_mac, dst_mac, ETH_ALEN);
    memcpy(hdr->src_mac, local_mac, ETH_ALEN);
    hdr->type = (type >> 8) | (type << 8);

    memcpy(buffer + ETH_HLEN, payload, payload_len);

    int total_len = ETH_HLEN + payload_len;
    raw_send(buffer, total_len);
}

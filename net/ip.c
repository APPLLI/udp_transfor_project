#include "ip.h"
#include "icmp.h"
#include "udp.h"
#include "arp.h"
#include "eth.h"
#include "config.h"
#include "../util/checksum.h"
#include "../util/byteorder.h"
#include <string.h>
#include <stdio.h>
#include <arpa/inet.h>

static uint32_t local_ip;
static uint16_t ip_id_counter = 0;

void ip_init(void) {
    inet_pton(AF_INET, LOCAL_IP_ADDR, &local_ip);
}

void ip_handle(const uint8_t *data, int len) {
    if (len < sizeof(struct ip_hdr)) {
        return;
    }

    const struct ip_hdr *hdr = (const struct ip_hdr *)data;
    
    uint8_t ihl = (hdr->ver_ihl & 0x0F) * 4;
    if (len < ihl) {
        return;
    }

    uint32_t dst_ip;
    memcpy(&dst_ip, hdr->dst_ip, 4);
    
    if (dst_ip != local_ip) {
        return;
    }

    const uint8_t *payload = data + ihl;
    int payload_len = ntohs_local(hdr->total_len) - ihl;

    switch (hdr->protocol) {
        case IP_PROTO_ICMP:
            icmp_handle(payload, payload_len);
            break;
        case IP_PROTO_UDP:
            udp_handle(payload, payload_len, hdr->src_ip);
            break;
        default:
            break;
    }
}

void ip_send(uint32_t dst_ip, uint8_t protocol, const uint8_t *payload, int payload_len) {
    const uint8_t *dst_mac = arp_lookup(dst_ip);
    if (!dst_mac) {
        arp_send_request(dst_ip);
        printf("ARP request sent for IP: 0x%x\n", dst_ip);
        return;
    }

    uint8_t buffer[MTU - ETH_HLEN];
    struct ip_hdr *hdr = (struct ip_hdr *)buffer;

    hdr->ver_ihl = 0x45;
    hdr->tos = 0;
    hdr->total_len = htons_local(sizeof(struct ip_hdr) + payload_len);
    hdr->id = htons_local(ip_id_counter++);
    hdr->frag_off = 0;
    hdr->ttl = IP_TTL;
    hdr->protocol = protocol;
    hdr->checksum = 0;
    
    memcpy(hdr->src_ip, &local_ip, 4);
    memcpy(hdr->dst_ip, &dst_ip, 4);

    hdr->checksum = checksum_calc((uint8_t *)hdr, sizeof(struct ip_hdr));

    memcpy(buffer + sizeof(struct ip_hdr), payload, payload_len);

    int total_len = sizeof(struct ip_hdr) + payload_len;
    eth_send(dst_mac, ETH_TYPE_IP, buffer, total_len);
}

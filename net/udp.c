#include "udp.h"
#include "ip.h"
#include "config.h"
#include "../util/checksum.h"
#include "../util/byteorder.h"
#include <string.h>
#include <stdio.h>
#include <arpa/inet.h>

void udp_handle(const uint8_t *data, int len, const uint8_t *src_ip) {
    if (len < sizeof(struct udp_hdr)) {
        return;
    }

    const struct udp_hdr *hdr = (const struct udp_hdr *)data;
    
    uint16_t dst_port = ntohs_local(hdr->dst_port);
    uint16_t src_port = ntohs_local(hdr->src_port);

    const uint8_t *payload = data + sizeof(struct udp_hdr);
    int payload_len = ntohs_local(hdr->length) - sizeof(struct udp_hdr);

    printf("UDP packet received: %d bytes from port %d to port %d\n", 
           payload_len, src_port, dst_port);
}

void udp_send(uint32_t dst_ip, uint16_t dst_port, const uint8_t *payload, int payload_len) {
    uint8_t buffer[sizeof(struct udp_hdr) + payload_len];
    struct udp_hdr *hdr = (struct udp_hdr *)buffer;

    hdr->src_port = htons_local(UDP_SRC_PORT);
    hdr->dst_port = htons_local(dst_port);
    hdr->length = htons_local(sizeof(struct udp_hdr) + payload_len);
    hdr->checksum = 0;

    memcpy(buffer + sizeof(struct udp_hdr), payload, payload_len);

    ip_send(dst_ip, IP_PROTO_UDP, buffer, sizeof(struct udp_hdr) + payload_len);
}

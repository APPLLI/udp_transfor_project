#include "arp.h"
#include "eth.h"
#include "config.h"
#include "../util/byteorder.h"
#include <string.h>
#include <stdio.h>
#include <arpa/inet.h>

struct arp_entry {
    uint32_t ip;
    uint8_t  mac[6];
    int      valid;
};

static struct arp_entry arp_table[ARP_CACHE_SIZE];
static uint32_t local_ip;

void arp_init(void) {
    memset(arp_table, 0, sizeof(arp_table));
    inet_pton(AF_INET, LOCAL_IP_ADDR, &local_ip);
}

void arp_handle(const uint8_t *data, int len) {
    if (len < sizeof(struct arp_hdr)) {
        return;
    }

    const struct arp_hdr *hdr = (const struct arp_hdr *)data;

    uint16_t htype = ntohs_local(hdr->htype);
    uint16_t ptype = ntohs_local(hdr->ptype);
    uint16_t oper = ntohs_local(hdr->oper);

    if (htype != ARP_HTYPE_ETHERNET || ptype != ARP_PTYPE_IP) {
        return;
    }

    uint32_t sender_ip;
    memcpy(&sender_ip, hdr->spa, 4);

    if (oper == ARP_OP_REQUEST) {
        uint32_t target_ip;
        memcpy(&target_ip, hdr->tpa, 4);
        
        if (target_ip == local_ip) {
            uint8_t buffer[sizeof(struct arp_hdr)];
            struct arp_hdr *reply = (struct arp_hdr *)buffer;

            reply->htype = htons_local(ARP_HTYPE_ETHERNET);
            reply->ptype = htons_local(ARP_PTYPE_IP);
            reply->hlen = 6;
            reply->plen = 4;
            reply->oper = htons_local(ARP_OP_REPLY);
            
            const uint8_t *local_mac = eth_get_local_mac();
            memcpy(reply->sha, local_mac, 6);
            memcpy(reply->spa, &local_ip, 4);
            memcpy(reply->tha, hdr->sha, 6);
            memcpy(reply->tpa, hdr->spa, 4);

            eth_send(hdr->sha, ETH_TYPE_ARP, buffer, sizeof(struct arp_hdr));
        }
    } else if (oper == ARP_OP_REPLY) {
        for (int i = 0; i < ARP_CACHE_SIZE; i++) {
            if (!arp_table[i].valid) {
                arp_table[i].ip = sender_ip;
                memcpy(arp_table[i].mac, hdr->sha, 6);
                arp_table[i].valid = 1;
                break;
            }
        }
    }
}

void arp_send_request(uint32_t dst_ip) {
    uint8_t buffer[sizeof(struct arp_hdr)];
    struct arp_hdr *req = (struct arp_hdr *)buffer;

    req->htype = htons_local(ARP_HTYPE_ETHERNET);
    req->ptype = htons_local(ARP_PTYPE_IP);
    req->hlen = 6;
    req->plen = 4;
    req->oper = htons_local(ARP_OP_REQUEST);

    const uint8_t *local_mac = eth_get_local_mac();
    memcpy(req->sha, local_mac, 6);
    memcpy(req->spa, &local_ip, 4);
    memset(req->tha, 0, 6);
    memcpy(req->tpa, &dst_ip, 4);

    uint8_t broadcast[6] = {0xff, 0xff, 0xff, 0xff, 0xff, 0xff};
    eth_send(broadcast, ETH_TYPE_ARP, buffer, sizeof(struct arp_hdr));
}

const uint8_t *arp_lookup(uint32_t ip) {
    for (int i = 0; i < ARP_CACHE_SIZE; i++) {
        if (arp_table[i].valid && arp_table[i].ip == ip) {
            return arp_table[i].mac;
        }
    }
    return NULL;
}

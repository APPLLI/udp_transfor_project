#include "icmp.h"
#include "ip.h"
#include "../util/checksum.h"
#include "../util/byteorder.h"
#include <string.h>
#include <stdio.h>

void icmp_handle(const uint8_t *data, int len) {
    if (len < sizeof(struct icmp_hdr)) {
        return;
    }

    const struct icmp_hdr *hdr = (const struct icmp_hdr *)data;

    if (hdr->type == ICMP_TYPE_ECHO_REQUEST) {
        printf("ICMP Echo Request received\n");
    }
}

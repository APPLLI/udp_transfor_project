#include "send_image.h"
#include "../net/udp.h"
#include "../net/arp.h"
#include "../util/byteorder.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_CHUNK_SIZE 1500

void send_image(const char *filename, const char *dst_ip_str, uint16_t dst_port) {
    FILE *fp = fopen(filename, "rb");
    if (!fp) {
        perror("fopen");
        return;
    }

    fseek(fp, 0, SEEK_END);
    long file_size = ftell(fp);
    fseek(fp, 0, SEEK_SET);

    printf("Sending image: %s (%ld bytes)\n", filename, file_size);

    uint32_t dst_ip;
    inet_pton(AF_INET, dst_ip_str, &dst_ip);

    uint8_t packet_buf[MAX_CHUNK_SIZE + 8];
    uint32_t total_packets = (file_size + MAX_CHUNK_SIZE - 1) / MAX_CHUNK_SIZE;
    uint32_t seq_num = 0;

    uint8_t chunk[MAX_CHUNK_SIZE];
    size_t bytes_read;
    
    while ((bytes_read = fread(chunk, 1, MAX_CHUNK_SIZE, fp)) > 0) {
        uint32_t net_seq = htonl_local(seq_num);
        uint32_t net_total = htonl_local(total_packets);
        
        memcpy(packet_buf, &net_seq, 4);
        memcpy(packet_buf + 4, &net_total, 4);
        memcpy(packet_buf + 8, chunk, bytes_read);

        udp_send(dst_ip, dst_port, packet_buf, bytes_read + 8);

        printf("Sent packet %u/%u (%zu bytes)\n", seq_num + 1, total_packets, bytes_read);
        
        seq_num++;
        usleep(1000);
    }

    fclose(fp);
    printf("Image sent successfully!\n");
}

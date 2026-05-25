#include "raw_socket.h"
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <linux/if.h>
#include <linux/if_packet.h>
#include <linux/if_ether.h>
#include <netinet/in.h>
#include <arpa/inet.h>

static int sock_fd = -1;
static int if_index = -1;

int raw_socket_init(const char *ifname) {
    struct ifreq ifr;
    struct sockaddr_ll sll;

    sock_fd = socket(AF_PACKET, SOCK_RAW, htons(ETH_P_ALL));
    if (sock_fd < 0) {
        perror("socket");
        return -1;
    }

    memset(&ifr, 0, sizeof(ifr));
    strncpy(ifr.ifr_name, ifname, IFNAMSIZ - 1);
    if (ioctl(sock_fd, SIOCGIFINDEX, &ifr) < 0) {
        perror("ioctl SIOCGIFINDEX");
        close(sock_fd);
        return -1;
    }
    if_index = ifr.ifr_ifindex;

    memset(&sll, 0, sizeof(sll));
    sll.sll_family = AF_PACKET;
    sll.sll_ifindex = if_index;
    sll.sll_protocol = htons(ETH_P_ALL);
    
    if (bind(sock_fd, (struct sockaddr *)&sll, sizeof(sll)) < 0) {
        perror("bind");
        close(sock_fd);
        return -1;
    }

    return 0;
}

int raw_send(const uint8_t *data, int len) {
    if (sock_fd < 0) {
        return -1;
    }
    
    struct sockaddr_ll sll;
    memset(&sll, 0, sizeof(sll));
    sll.sll_family = AF_PACKET;
    sll.sll_ifindex = if_index;
    sll.sll_halen = ETH_ALEN;
    
    int ret = sendto(sock_fd, data, len, 0, 
                     (struct sockaddr *)&sll, sizeof(sll));
    return ret;
}

int raw_recv(uint8_t *buf, int bufsize) {
    if (sock_fd < 0) {
        return -1;
    }
    
    int ret = recv(sock_fd, buf, bufsize, 0);
    return ret;
}

void raw_socket_close(void) {
    if (sock_fd >= 0) {
        close(sock_fd);
        sock_fd = -1;
    }
}

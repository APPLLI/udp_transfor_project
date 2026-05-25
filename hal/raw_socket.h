#ifndef RAW_SOCKET_H
#define RAW_SOCKET_H

#include <stdint.h>

int raw_socket_init(const char *ifname);
int raw_send(const uint8_t *data, int len);
int raw_recv(uint8_t *buf, int bufsize);
void raw_socket_close(void);

#endif

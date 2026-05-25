#ifndef SEND_IMAGE_H
#define SEND_IMAGE_H

#include <stdint.h>

void send_image(const char *filename, const char *dst_ip_str, uint16_t dst_port);

#endif

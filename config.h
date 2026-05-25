#ifndef CONFIG_H
#define CONFIG_H

#define IF_NAME "eth0"

#define MTU 1500

#define LOCAL_IP_ADDR   "192.168.1.100"
#define LOCAL_MAC_ADDR  {0xb8, 0x27, 0xeb, 0x12, 0x34, 0x56}

#define UDP_SRC_PORT 8888

#define IMAGE_CHUNK_SIZE 1024

#define ARP_CACHE_SIZE 16
#define ARP_TIMEOUT_SEC 60

#define IP_TTL 64

#endif

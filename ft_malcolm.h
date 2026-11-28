#ifndef FT_MALCOLM
#define FT_MALCOLM

#include <stdio.h>
#include <unistd.h>
#include <stdbool.h>
#include <stdint.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <net/ethernet.h>
#include <linux/if_packet.h>
#include <net/if.h>
#include <sys/types.h>
#include <ifaddrs.h>
#include <stdlib.h>
#include <signal.h>

#define RESET   "\033[0m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define CYAN    "\033[36m"
#define BOLD    "\033[1m"
#define PRINT_ERROR(str) fprintf(stderr, RED BOLD"[!] "str"\n"RESET)

typedef struct arp_params {
    uint8_t source_ip[4];
    uint8_t source_mac[6];
    uint8_t target_ip[4];
    uint8_t target_mac[6];
} arp_params;

typedef struct __attribute__((__packed__)) arp_packet {
    uint16_t    hardware_type;
    uint16_t    protocol_type;
    uint8_t     hardware_size;
    uint8_t     protocol_address_length;
    uint16_t    op_code;
    uint8_t     source_hardware_addr[6];
    uint8_t     source_protocol_addr[4];
    uint8_t     target_hardware_addr[6];
    uint8_t     target_protocol_addr[4];
} arp_packet;

typedef struct __attribute__((__packed__)) eth_arp_frame {
    struct ether_header eth;
    arp_packet           arp;
} eth_arp_frame;

size_t	ft_strlcpy(char *dst, const char *src, size_t size);
size_t	ft_strlen(const char *str);
int	    ft_memcmp(const void *s1, const void *s2, size_t n);
void	*ft_memset(void *s, int c, size_t n);
void	*ft_memcpy(void *dest, const void *src, size_t n);
long	ft_atoi(const char *str);
bool    parse_ip(char *str, uint8_t ip[4]);
bool    parse_mac(char *str, uint8_t mac[6]);
bool    is_valid_number(char *str);
bool    contains_dot(char *str);
void    print_packet_info(arp_packet *packet, bool is_incomming);
void    print_arp_params(const arp_params *params);
bool    resolve_hostname(const char *str, uint8_t ip[4]);
void    print_banner(void);

#endif
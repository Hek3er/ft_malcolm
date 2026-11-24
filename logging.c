#include "ft_malcolm.h"

#define TABLE_WIDTH 20

void print_banner(void)
{
    printf("\e[1;37m  +--------------------------+\n");
    printf("  |  [A]---->(*)<----[B]     |\n");
    printf("  |           |              |\n");
    printf("  |        ft_malcolm        |\n");
    printf("  +--------------------------+\e[0m\n");
}

void print_row_hex(const char *label, unsigned int value, int hexwidth)
{
    printf("| %-20s | %0*x%-*s|\n", label, hexwidth, value, TABLE_WIDTH - hexwidth, "");
}

int count_digits(int v)
{
    int n = 1;
    v /= 10;
    while (v > 0) {
        n++;
        v /= 10;
    }
    return n;
}

void print_row_str(const char *label, uint8_t *arr, int size, char sep, bool is_decimal)
{
    int chars_printed = 0;
    printf("| %-20s | ", label);
    for (int i = 0; i < size; i++) {
        if (is_decimal) {
            printf("%d", arr[i]);
            chars_printed += count_digits(arr[i]);
        } else {
            printf("%02x", arr[i]);
            chars_printed += 2;
        }
        if (i != size - 1) {
            printf("%c", sep);
            chars_printed += 1;
        }
    }
    printf("%-*s|\n", TABLE_WIDTH- chars_printed, "");
}

void print_packet_info(arp_packet *packet, bool is_incomming)
{
    char *incomming_text = "Incomming Packet";
    char *outcomming_text = "Outcomming Packet";
    printf("+--------------------------------------------+\n");
    if (is_incomming) {
        printf("|%14s%s%-14s|\n", "", incomming_text, "");
    } else {
        printf("|%13s%s%-14s|\n", "", outcomming_text, "");
    }
    printf("+----------------------+---------------------+\n");
    print_row_hex("Hardware_type",           ntohs(packet->hardware_type), 4);
    print_row_hex("Protocol_type",           ntohs(packet->protocol_type), 4);
    print_row_hex("Hardware_length",         packet->hardware_size, 2);
    print_row_hex("Protocol_length",         packet->protocol_address_length, 2);
    print_row_hex("Op_code",                 ntohs(packet->op_code), 4);
    printf("+----------------------+---------------------+\n");
    print_row_str("Source_hw_addr",  packet->source_hardware_addr, 6, ':', false);
    print_row_str("Source_proto_addr", packet->source_protocol_addr, 4, '.', true);
    print_row_str("Target_hw_addr",  packet->target_hardware_addr, 6, ':', false);
    print_row_str("Target_proto_addr", packet->target_protocol_addr, 4, '.', true);
    printf("+----------------------+---------------------+\n");
}

void print_arp_params(const arp_params *params)
{
    if (!params)
        return;

    printf("Source IP   : %u.%u.%u.%u\n",
           params->source_ip[0], params->source_ip[1],
           params->source_ip[2], params->source_ip[3]);

    printf("Source MAC  : %02x:%02x:%02x:%02x:%02x:%02x\n",
           params->source_mac[0], params->source_mac[1],
           params->source_mac[2], params->source_mac[3],
           params->source_mac[4], params->source_mac[5]);

    printf("Target IP   : %u.%u.%u.%u\n",
           params->target_ip[0], params->target_ip[1],
           params->target_ip[2], params->target_ip[3]);

    printf("Target MAC  : %02x:%02x:%02x:%02x:%02x:%02x\n",
           params->target_mac[0], params->target_mac[1],
           params->target_mac[2], params->target_mac[3],
           params->target_mac[4], params->target_mac[5]);
}
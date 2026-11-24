#include "ft_malcolm.h"

bool is_valid_number(char *str) {
   for (size_t i = 0; i < ft_strlen(str); i++) {
        if (str[i] < '0' || str[i] > '9') {
            return false;
        }
    }
    return true;
}

bool contains_dot(char *str) {
    for (size_t i = 0; i < ft_strlen(str); i++) {
        if (str[i] == '.') {
            return true;
        }
    }
    return false;
}

bool parse_ip(char *str, uint8_t ip[4]) {

    if (str == NULL) {
        PRINT_ERROR("Invalid ip\n");
        return false;
    }
    // the maximum lenght of decimal represented ip address is 10 characters : 255.255.255.255 -> 4294967295
    
    if (ft_strlen(str) <= 10 && !contains_dot(str) && is_valid_number(str)) {
        long value = ft_atoi(str);

        if (value > UINT32_MAX || value < 0) {
            PRINT_ERROR("Invalid ip\n");
            return false;
        }
        ip[0] = (value >> 24) & 0xFF;
        ip[1] = (value >> 16) & 0xFF;
        ip[2] = (value >> 8) & 0xFF;
        ip[3] = value & 0xFF;
        return true;
        
    }

    int res = inet_pton(AF_INET, str, ip);
    if (res == 1) {
        return true;
    }
    return resolve_hostname(str, ip);
}

bool parse_mac(char *str, uint8_t mac[6]) {
    if (str == NULL) {
        PRINT_ERROR("Invalid mac\n");
        return false;
    }
    uint8_t accumulator = 0;
    uint8_t x = 0;
    for (int i = 0; i < 17; i++) {

        if ((i % 3) == 2)
        {
            if (str[i] != ':') {
                PRINT_ERROR("Invalid mac\n");
                return false;
            }
            continue;
        }

        if (str[i] >= '0' && str[i] <= '9')
            accumulator = (accumulator << 4) | (str[i] - '0');
        else if (str[i] >= 'a' && str[i] <= 'f')
            accumulator = (accumulator << 4) | (str[i] - 'a' + 10);
        else if (str[i] >= 'A' && str[i] <= 'F') 
            accumulator = (accumulator << 4) | (str[i] - 'A' + 10);
        else {
            PRINT_ERROR("Invalid mac\n");
            return false;
        }

        if ((i % 3) == 1) {
            mac[x++] = accumulator;
            accumulator = 0;
        }
    }

    if (str[17] != '\0') {
        PRINT_ERROR("Invalid mac\n");
        return false;
    }
    return true;
}
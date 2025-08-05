#include<stdio.h>
/*
Name:Vidya V K
Date:
Description:
Sample Input:
Sample output:
*/
#include <stdio.h>
#include <stdint.h>

// Function to compute checksum for 8-bit data
uint8_t checksum_8bit(uint8_t *data, size_t len) {
    uint16_t sum = 0;
    for (size_t i = 0; i < len; i++) {
        sum += data[i];
        if (sum > 0xFF) {
            sum = (sum & 0xFF) + 1;
        }
    }
    return ~sum;
}

// Function to compute checksum for 12-bit data
uint16_t checksum_12bit(uint16_t *data, size_t len) {
    uint32_t sum = 0;
    for (size_t i = 0; i < len; i++) {
        sum += data[i];
        if (sum > 0xFFF) {
            sum = (sum & 0xFFF) + 1;
        }
    }
    return ~sum & 0xFFF;
}

// Function to compute checksum for 16-bit data
uint16_t checksum_16bit(uint16_t *data, size_t len) {
    uint32_t sum = 0;
    for (size_t i = 0; i < len; i++) {
        sum += data[i];
        if (sum > 0xFFFF) {
            sum = (sum & 0xFFFF) + (sum >> 16);
        }
    }
    return ~sum & 0xFFFF;
}

int main() {
    int n;
    
    // 8-bit input
    printf("Enter the number of 8-bit values: ");
    scanf("%d", &n);
    uint8_t data_8bit[n];
    printf("Enter %d 8-bit values (hex format):\n", n);
    for (int i = 0; i < n; i++) {
        scanf("%hhx", &data_8bit[i]);
    }
    printf("8-bit Checksum: 0x%02X\n", checksum_8bit(data_8bit, n));

    // 12-bit input
    printf("Enter the number of 12-bit values: ");
    scanf("%d", &n);
    uint16_t data_12bit[n];
    printf("Enter %d 12-bit values (hex format):\n", n);
    for (int i = 0; i < n; i++) {
        scanf("%hx", &data_12bit[i]);
    }
    printf("12-bit Checksum: 0x%03X\n", checksum_12bit(data_12bit, n));

    // 16-bit input
    printf("Enter the number of 16-bit values: ");
    scanf("%d", &n);
    uint16_t data_16bit[n];
    printf("Enter %d 16-bit values (hex format):\n", n);
    for (int i = 0; i < n; i++) {
        scanf("%hx", &data_16bit[i]);
    }
    printf("16-bit Checksum: 0x%04X\n", checksum_16bit(data_16bit, n));

    return 0;
}


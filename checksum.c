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
#include <string.h>

// Function to compute checksum for 8-bit data
uint8_t checksum_8bit(uint8_t *data, size_t len) {
    uint16_t sum = 0;  // Sum of data (16 bits for intermediate overflow handling)
    for (size_t i = 0; i < len; i++) {
        sum += data[i];  // Add each byte to the sum
        if (sum > 0xFF) {  // If sum exceeds 8 bits (255), wrap it around
            sum = (sum & 0xFF) + 1;  // Carry around
        }
    }
    return ~sum;  // Return one's complement of the sum (invert all bits)
}

// Function to compute checksum for 12-bit data
uint16_t checksum_12bit(uint16_t *data, size_t len) {
    uint32_t sum = 0;  // Sum of data (32 bits to handle overflow)
    for (size_t i = 0; i < len; i++) {
        sum += data[i];  // Add each 12-bit value to the sum
        if (sum > 0xFFF) {  // If sum exceeds 12 bits (4095), wrap it around
            sum = (sum & 0xFFF) + 1;  // Carry around
        }
    }
    return ~sum & 0xFFF;  // Return one's complement and mask to 12 bits
}

// Function to compute checksum for 16-bit data
uint16_t checksum_16bit(uint16_t *data, size_t len) {
    uint32_t sum = 0;  // Sum of data (32 bits to handle overflow)
    for (size_t i = 0; i < len; i++) {
        sum += data[i];  // Add each 16-bit value to the sum
        if (sum > 0xFFFF) {  // If sum exceeds 16 bits (65535), wrap it around
            sum = (sum & 0xFFFF) + (sum >> 16);  // Carry around
        }
    }
    return ~sum & 0xFFFF;  // Return one's complement and mask to 16 bits
}

int main() {
    // Example data (8-bit)
    uint8_t data_8bit[] = {0x45, 0x00, 0x12, 0x34};
    size_t len_8bit = sizeof(data_8bit);
    printf("8-bit Checksum: 0x%02X\n", checksum_8bit(data_8bit, len_8bit));

    // Example data (12-bit)
    uint16_t data_12bit[] = {0x450, 0x12F, 0x000};
    size_t len_12bit = sizeof(data_12bit);
    printf("12-bit Checksum: 0x%03X\n", checksum_12bit(data_12bit, len_12bit));

    // Example data (16-bit)
    uint16_t data_16bit[] = {0x4500, 0x0012, 0x0000};
    size_t len_16bit = sizeof(data_16bit);
    printf("16-bit Checksum: 0x%04X\n", checksum_16bit(data_16bit, len_16bit));

    return 0;
}


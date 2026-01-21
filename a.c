#include<stdint.h>
#include<stdio.h>
uint8_t Calculate_crc8(const uint8_t *data, const uint32_t len) {
    const uint8_t crc8 = 0x07;
    uint8_t crc = 0x00;
    uint32_t i = 0;
    uint8_t j = 0;
    for (i = 0; i < len; i++) {
        crc ^= data[i];
        for (j = 0; j < 8; j++) {
            if (crc & 0x80) {
                crc <<= 1;
                crc ^= crc8;
            } else {
                crc <<= 1;
            }
        }
    }
    return crc;
}

int main() {
    uint8_t arr[2]={0x30,0x90};
    printf("%d",Calculate_crc8(arr,2));
    return 0;
}
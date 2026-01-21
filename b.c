#include<stdint.h>
#include<stdbool.h>
#include<stdio.h>
#define PRINT printf
typedef uint32_t U32;
typedef uint16_t U16;
typedef uint8_t U8;
typedef int32_t sint32;
typedef int16_t sint16;
typedef int8_t sint8;


int ReadTestConfigure() {
    char read = 'A';
    int a = 0;
    read = getchar();
    getchar();
    if (read >= '0' && read < '9') {
        a = read - '0';
    } else {
        a = -1;
    }
    return a;
}

sint32 new_hal_uart_Party_test() {
    U8 parity_list[3] = {0, 1, 2};
    U8 Device2MemoryData[512] = {0};
    U32 bufLen = 512, recvLen = 0;
    U8 recvCount = 10;
    int parityTested = 0;
    U16 testCount = 0;
    U8 j = 1;
    while (j) {
        PRINT("please input test config:");
        parityTested = ReadTestConfigure();
        for (U8 i = 0; i < 3; i++) {
            if (parityTested == (int) parity_list[i]) {
                j = 0;
                break;
            } else {

            } 
        }
    }

    for (U8 j = 0; j < recvCount;) {
        recvLen = 10;
        testCount++;
        testCount++;
        if (recvLen > 0) {
            PRINT("uart4 parity = %d, recv len = %d\r\n", parityTested, recvLen);
            j++;
        } else {

        }

    }
    PRINT("Accuracy = %d %%\r\n ", (int) (100*recvCount / testCount));
    
    return 0;
}

int main() {

    printf("%d", new_hal_uart_Party_test());
    return 0;
}
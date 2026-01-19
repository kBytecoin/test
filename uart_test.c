#include<stdint.h>
#include<stdbool.h>
typedef uint32_t U32;
typedef uint16_t U16;
typedef uint8_t U8;
typedef int32_t sint32;
typedef int16_t sint16;
typedef int8_t sint8;

sint32 hal_uart_set_baud_test(void *para)
{
    U32 baud_list[] = {9600, 14400, 19200, 38400, 56000, 57600, 115200, 128000, 230400, 256000, 
                      460800, 512000, 921600};
    
    U8 Device2MemoryData[512] = {0};
    U32 bufLen = 512, recvLen = 0;
    
    for (U32 i = 0; i < ARRAY_SIZE(baud_list); ) {
        HAL_UartSetBaudRate(HAL_UART4, baud_list[i]);
        bufLen = 512;
        recvLen = 0;
        recvLen = HAL_UartReceive(HAL_UART4, Device2MemoryData, bufLen);
        if (recvLen > 0) {
            if ((Device2MemoryData[0] == '0') && (Device2MemoryData[1] == '1')) {
                PRINT("uart4 baud %d, recv len = %d\r\n", baud_list[i], recvLen);
                HAL_UartTransmit(HAL_UART4, Device2MemoryData, recvLen, 100);
                i++;
            }
        } else {
          
        }
        Mcu_udelay(100 * 1000);
    }
    
    return 0;
}

/*test不同波特率、不匹配波特率和修正*/

//前置函数
typedef struct UART{
    int a;
    int b;
    
}UART;
void HAL_UartSetBaudRate(UART* UART,uint32_t baud);//设置波特率
int HAL_UartReceive(UART* UART, int* data, uint32_t recvLen, uint16_t timeOut);//接收，返回接收长度
void HAL_UartTransmit(UART* UART, int* data, uint32_t recvLen, uint16_t timeOut);//发送

//测试函数
sint32 hal_uart_set_baud_test(void *para)
{
    U32 baud_list[] = {9600, 14400, 19200, 38400, 56000, 57600, 115200,
                        128000, 230400, 256000, 460800, 512000, 921600};
    
    U8 Device2MemoryData[512] = {0};
    U32 bufLen = 512, recvLen = 0;
    
    for (U32 i = 0; i < ARRAY_SIZE(baud_list); ) {
        HAL_UartSetBaudRate(HAL_UART4, baud_list[i]);
        bufLen = 512;
        recvLen = 0;
        recvLen = HAL_UartReceive(HAL_UART4, Device2MemoryData, bufLen);
        if (recvLen > 0) {
            if ((Device2MemoryData[0] == '0') && (Device2MemoryData[1] == '1')) {
                PRINT("uart4 baud %d, recv len = %d\r\n", baud_list[i], recvLen);
                HAL_UartTransmit(HAL_UART4, Device2MemoryData, recvLen, 100);
                i++;
            }
        } else {
          
        }
        Mcu_udelay(100 * 1000);
    }
    return 0;
}


/*test持续流量*/

//前置函数
typedef struct UART{
    int a;
    int b;
    
}UART;
void HAL_UartSetBaudRate(UART* UART,uint32_t baud);//设置波特率
int HAL_UartReceive(UART* UART, int* data, uint32_t recvLen, uint16_t timeOut);//接收，返回接收长度
void HAL_UartTransmit(UART* UART, int* data, uint32_t recvLen, uint16_t timeOut);//发送

//测试函数
sint32 hal_uart_flow_test(void *para)
{
    U32 baud = 256000; 
    U8 Device2MemoryData[65536] = {0};
    U32 bufLen = 65536, recvLen = 0;
    U16 recvCount = 20;

    HAL_UartSetBaudRate(HAL_UART4, baud);
    for (U8 i = 0; i < recvCount; ) {
        recvLen = HAL_UartReceive(HAL_UART4, Device2MemoryData, bufLen);
        if (recvLen > 0) {
            PRINT("ID: %d, recv len = %d\r\n", i, recvLen);
            HAL_UartTransmit(HAL_UART4, Device2MemoryData, recvLen, 100);
        } else {
            PRINT("Uart Interrupted");
            return -1;
        }
        Mcu_udelay(100 * 1000);
        i++;
    }
    
    return 0;
}



/*test数据位、校验位、停止位不匹配*/

//前置函数
typedef struct UART{
    int a;
    int b;

}UART;
void HAL_UartSetBaudRate(UART* UART,uint32_t baud);//设置波特率
void HAL_UartSetWordlength(UART* UART, uint8_t wordLenBits);//设置数据位大小7/8
void HAL_UartSetStopBits(UART* UART, uint8_t stopBits);//设置停止位大小1/2
void HAL_UartSetParty(UART* UART, uint8_t Party);//设置校验位大小无/奇/偶
int HAL_UartReceive(UART* UART, int* data, uint32_t recvLen, uint16_t timeOut);//接收，返回接收长度
void HAL_UartTransmit(UART* UART, int* data, uint32_t recvLen, uint16_t timeOut);//发送

uint8_t Calculate_crc8(const uint8_t *data, const uint32_t len) 
{
    const U8 crc8 = 0x07;
    U8 crc = 0x00;
    for (U32 i = 0; i < len; i++) {
        crc ^= data[i];
        for (U8 j = 0; j < 8; j++) {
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

//测试函数
sint32 hal_uart_Match_test(void *para)
{
    U32 baud = 115200; 
    U8 wordLenBits_list[2] = {7, 8};
    U8 stopBits_list[2] = {1, 2};
    U8 partybit_list[3] = {0, 1, 2};
    U8 Device2MemoryData[512] = {0};
    U32 bufLen = 512, recvLen = 0;
    int trueFlag = 0;

    HAL_UartSetBaudRate(HAL_UART4, baud);
    HAL_UartSetWordlength(HAL_UART4, wordLenBits_list[0]);
    HAL_UartSetStopBits(HAL_UART4, stopBits_list[0]);
    HAL_UartSetParty(HAL_UART4, partybit_list[0]);

    for (U8 i = 0; i < 2; ) {
        HAL_UartSetWordlength(HAL_UART4, wordLenBits_list[i]);
        trueFlag = 0;
        for (U8 j = 0; j < 10; j++) {
            recvLen = HAL_UartReceive(HAL_UART4, Device2MemoryData, bufLen);
            if (recvLen > 0) {
                if (Calculate_crc8(Device2MemoryData, recvLen) == 0) {
                    trueFlag++;
                } else {

                }  
                PRINT("uart4 wordlen = %d, recv len = %d\r\n", wordLenBits_list[i], recvLen);
                HAL_UartTransmit(HAL_UART4, Device2MemoryData, recvLen, 100);
                j++;
            } else {

            }
            Mcu_udelay(100 * 1000);
        }
        PRINT("Accuracy = %d %%\r\n ", (10*trueFlag));
        i++;
    }

        for (U8 i = 0; i < 2; ) {
        HAL_UartSetWordlength(HAL_UART4, stopBits_list[i]);
        trueFlag = 0;
        for (U8 j = 0; j < 10; j++) {
            recvLen = HAL_UartReceive(HAL_UART4, Device2MemoryData, bufLen);
            if (recvLen > 0) {
                if (Calculate_crc8(Device2MemoryData, recvLen) == 0) {
                    trueFlag++;
                } else {

                }
                PRINT("uart4 stopbits = %d, recv len = %d\r\n", stopBits_list[i], recvLen);
                HAL_UartTransmit(HAL_UART4, Device2MemoryData, recvLen, 100);
                j++;
            } else {

            }
            Mcu_udelay(100 * 1000);
        }
        PRINT("Accuracy = %d %%\r\n ", (10*trueFlag));
        i++;
    }

        for (U8 i = 0; i < 3; ) {
        HAL_UartSetPartybit(HAL_UART4, partybit_list[i]);
        trueFlag = 0;
        for (U8 j = 0; j < 10; j++) {
            recvLen = HAL_UartReceive(HAL_UART4, Device2MemoryData, bufLen);
            if (recvLen > 0) {
                if (Calculate_crc8(Device2MemoryData, recvLen) == 0) {
                    trueFlag++;
                } else {

                }
                PRINT("uart4 partybit = %d, recv len = %d\r\n", partybit_list[i], recvLen);
                HAL_UartTransmit(HAL_UART4, Device2MemoryData, recvLen, 100);
                j++;
            } else {

            }
            Mcu_udelay(100 * 1000);
        }
        PRINT("Accuracy = %d %%\r\n ", (10*trueFlag));
        i++;
    }

    return 0;
}
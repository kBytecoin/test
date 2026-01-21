#include<stdint.h>
#include<stdbool.h>
typedef uint32_t U32;
typedef uint16_t U16;
typedef uint8_t U8;
typedef int32_t sint32;
typedef int16_t sint16;
typedef int8_t sint8;

/*前置函数*/
typedef struct UART{
    int a;
    int b;

}UART;//串口结构体

void HAL_UartSetBaudRate(UART* UART,U32 baud);//设置波特率
void HAL_UartSetWordlength(UART* UART, U8 wordLenBits);//设置数据位大小7/8
void HAL_UartSetStopBits(UART* UART, U8 stopBits);//设置停止位大小1/2
void HAL_UartSetPartyBit(UART* UART, U8 Party);//设置校验位大小无/奇/偶
int HAL_UartReceive(UART* UART, U8* data, U32 recvLen);//接收，返回接收长度
void HAL_UartTransmit(UART* UART, U8* data, U32 recvLen, U32 timeOut);//发送
int ReadTestConfigure();//读取测试信息,输入0-9转化为数字，输入其他转为-1

UART* HAL_UART4;

/*验证CRC-8*/ 
uint8_t Calculate_crc8(const uint8_t *dataWithCrc, const uint32_t len) 
{
    const U8 crc8 = 0x07;
    U8 crc = 0x00;
    for (U32 i = 0; i < len; i++) {
        crc ^= dataWithCrc[i];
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

/*test不同波特率、不匹配波特率和修正*/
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
sint32 hal_uart_flow_test(void *para)
{
    U32 baud = 256000; 
    U8 Device2MemoryData[65536] = {0};
    U32 bufLen = 65536, recvLen = 0;
    U16 recvCount = 20;

    HAL_UartSetBaudRate(HAL_UART4, baud);
    for (U8 i = 0; i < recvCount; ) {
        recvLen = HAL_UartReceive(HAL_UART4, Device2MemoryData, bufLen);
        if (recvLen > 0 && Calculate_crc8(Device2MemoryData, recvLen)) {
            PRINT("recvCount: %d, recv len = %d\r\n", i, recvLen);
            HAL_UartTransmit(HAL_UART4, Device2MemoryData, recvLen, 100);
        } else {
            PRINT("Uart");

        }
        Mcu_udelay(100 * 1000);
        i++;
    }

    return 0;
}


/*test数据位不匹配*/
sint32 hal_uart_WordLenBits_test(void *para)
{
    U8 wordLenBits_list[2] = {5, 6, 7, 8};
    U8 Device2MemoryData[512] = {0};
    U32 bufLen = 512, recvLen = 0;
    U8 trueFlag = 0;
    U8 recvCount = 10;

    HAL_UartSetWordlength(HAL_UART4, wordLenBits_list[0]);

    for (U8 i = 0; i < ARRAY_SIZE(wordLenBits_list); ) {
        HAL_UartSetWordlength(HAL_UART4, wordLenBits_list[i]);
        trueFlag = 0;
        for (U8 j = 0; j < recvCount; j++) {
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
            Mcu_udelay(1000 * 1000);
        }
        PRINT("Accuracy = %d %%\r\n ", (10*trueFlag));
        i++;
    }

    return 0;
}


/*test停止位不匹配*/
sint32 hal_uart_StopBits_test(void *para) {
    U8 stopBits_list[4] = {5, 10, 15, 20};//(0.5, 1, 1.5, 2)
    U8 Device2MemoryData[512] = {0};
    U32 bufLen = 512, recvLen = 0;
    U8 trueFlag = 0;
    U8 recvCount = 10;

    HAL_UartSetStopBits(HAL_UART4, stopBits_list[0]);

    for (U8 i = 0; i < ARRAY_SIZE(stopBits_list); ) {
    HAL_UartSetStopBits(HAL_UART4, stopBits_list[i]);
    trueFlag = 0;
        for (U8 j = 0; j < recvCount; j++) {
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

    return 0;
}


/*test校验位不匹配*/
sint32 hal_uart_Party_test(void *para) {
    U8 parity_list[3] = {0, 1, 2};
    U8 Device2MemoryData[512] = {0};
    U32 bufLen = 512, recvLen = 0;
    U8 trueFlag = 0;
    U8 recvCount = 10;

    HAL_UartSetPartyBit(HAL_UART4, parity_list[0]);

    for (U8 i = 0; i < ARRAY_SIZE(parity_list); ) {
        HAL_UartSetPartyBit(HAL_UART4, parity_list[i]);
        trueFlag = 0;
        for (U8 j = 0; j < recvCount; j++) {
            recvLen = HAL_UartReceive(HAL_UART4, Device2MemoryData, bufLen);
            if (recvLen > 0) {
                if (Calculate_crc8(Device2MemoryData, recvLen) == 0) {
                    trueFlag++;
                } else {

                }
                PRINT("uart4 parity = %d, recv len = %d\r\n", parity_list[i], recvLen);
                HAL_UartTransmit(HAL_UART4, Device2MemoryData, recvLen, 100);
                j++;
            } else {

            }
            Mcu_udelay(1000 * 1000);
        }
        PRINT("Accuracy = %d %%\r\n ", (10*trueFlag));
        i++;
    }
    
    return 0;
}

/*新——test校验位不匹配*/
sint32 new_hal_uart_Party_test(void *para) {
    U8 parity_list[3] = {0, 1, 2};
    U8 Device2MemoryData[512] = {0};
    U32 bufLen = 512, recvLen = 0;
    U8 recvCount = 10;
    int parityTested = 0;
    U16 testCount = 0;
    
    U8 j = 1;
    while (j) {
        PRINT("please input parity config:");
        parityTested = ReadTestConfigure();
        for (U8 i = 0; i < ARRAY_SIZE(parity_list); i++) {
            if (parityTested == (int) parity_list[i]) {
                j = 0;
                break; 
            } else {

            }
        }
    }

    HAL_UartSetPartyBit(HAL_UART4, parityTested);
    for (U8 j = 0; j < recvCount;) {
        recvLen = HAL_UartReceive(HAL_UART4, Device2MemoryData, bufLen);
        testCount++;
        if (recvLen > 0 && (Calculate_crc8(Device2MemoryData, recvLen) == 0)) {
            PRINT("uart4 parity = %d, recv len = %d\r\n", parityTested, recvLen);
            HAL_UartTransmit(HAL_UART4, Device2MemoryData, recvLen, 100);
            j++;
        } else {

        }
        Mcu_udelay(1000 * 1000);
    }
    PRINT("Accuracy = %d %%\r\n ", (int) (100*recvCount / testCount));
    
    return 0;
}
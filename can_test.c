#include<stdint.h>
#include<stdbool.h>
typedef uint32_t U32;
typedef uint16_t U16;
typedef uint8_t U8;
typedef int32_t sint32;
typedef int16_t sint16;
typedef int8_t sint8;

//前置函数
typedef struct CAN{
    int a;
    int b;

}CAN;//串口结构体

void HAL_UartSetBaudRate(CAN* UART,U32 baud);//设置波特率
void HAL_UartTransmit(CAN* UART, U8* data, U32 recvLen, U32 timeOut);//发送

CAN* HAL_CAN1;

/*test不同波特率、不匹配波特率和修正*/
sint32 hal_can_set_baud_test(void *para)
{
    U32 baud_list[] = {125000, 250000, 500000, 1000000, 3000000, 5000000};
    U8 Device2MemoryData[512] = {0};
    U32 bufLen = 512, recvLen = 0;
    
    for (U32 i = 0; i < ARRAY_SIZE(baud_list); ) {
        HAL_CanSetBaudRate(HAL_CAN1, baud_list[i]);
        bufLen = 512;
        recvLen = 0;
        recvLen = HAL_CanReceive(HAL_CAN1, Device2MemoryData, bufLen);
        if (recvLen > 0) {
            if (  ) {
                PRINT("can1 baud %d, recv len = %d\r\n", baud_list[i], recvLen);
                HAL_CanSend(HAL_CAN1, Device2MemoryData, recvLen, 100);
                i++;
            }
        } else {
          
        }
        Mcu_udelay(100 * 1000);
    }

    return 0;
}



#include "DAVE.h"
#include "BlowerSpeedCtrl.h"
#include "FanControl.h"
#include "CMSIS_RTOS/FREERTOS/Include1/cmsis_os.h"

extern osMessageQId hvacQueueId;
volatile uint8_t inBlowerSpeedCmd = 0U;
volatile uint8_t inRawByte0 = 0U;
volatile uint8_t inRawByte1 = 0U;
volatile uint32_t processedMessages = 0U;
volatile uint32_t lastHvacMessage = 0U;

static void displayBlowerSpeed(uint8_t speed)
{
    if ((speed & 1U) != 0U) DIGITAL_IO_SetOutputHigh(&DIGITAL_IO_0);
    else DIGITAL_IO_SetOutputLow(&DIGITAL_IO_0);
    if ((speed & 2U) != 0U) DIGITAL_IO_SetOutputHigh(&DIGITAL_IO_1);
    else DIGITAL_IO_SetOutputLow(&DIGITAL_IO_1);
    if ((speed & 4U) != 0U) DIGITAL_IO_SetOutputHigh(&DIGITAL_IO_2);
    else DIGITAL_IO_SetOutputLow(&DIGITAL_IO_2);
}

void runBlowerSpeedCtrl(void)
{
    osEvent event = osMessageGet(hvacQueueId, osWaitForever);
    if (event.status == osEventMessage)
    {
        lastHvacMessage = event.value.v;
        inBlowerSpeedCmd = (uint8_t)(event.value.v & 0xFFU);
        inRawByte0 = (uint8_t)((event.value.v >> 8U) & 0xFFU);
        inRawByte1 = (uint8_t)((event.value.v >> 16U) & 0xFFU);
        displayBlowerSpeed(inBlowerSpeedCmd);
        FanControl_Submit(inBlowerSpeedCmd);
        ++processedMessages;
    }
}

/* HVAC BCM Case Study 4 - CAN interrupt and message queue. */
#include "DAVE.h"
#include "BlowerSpeedCtrl.h"
#include "BlowerTest.h"
#include "FanControl.h"
#include "ExternalCan.h"
#include "CMSIS_RTOS/FREERTOS/Include1/cmsis_os.h"

volatile uint32_t g_stat_timer_ticks = 0U;
volatile uint32_t blowerCtrlRuns = 0U;
volatile uint32_t blowerTestRuns = 0U;
volatile uint32_t startupError = 0U;
volatile DAVE_STATUS_t appInitStatus;
osThreadId blowerCtrlThreadId;
osThreadId blowerTestThreadId;
osMessageQId hvacQueueId;
osThreadId adcThreadId;
volatile uint32_t adcSamples = 0U, adcErrors = 0U, adcDetailed = 0U;
volatile uint16_t adcRaw = 0U;
volatile uint8_t adcLedOn = 0U;
osMessageQDef(HvacQueue, 8U, uint32_t);
void initCanReception(void);

static void AdcThread(void const *argument);
osThreadDef(AdcThread, osPriorityLow, 1U, 512U);
static void BlowerCtrlThread(void const *argument);
static void BlowerTestThread(void const *argument);
osThreadDef(BlowerCtrlThread, osPriorityHigh, 1U, 1024U);
osThreadDef(BlowerTestThread, osPriorityNormal, 1U, 1024U);

void runtimeStatsISR(void)
{
    TIMER_ClearEvent(&TIMER_1);
    ++g_stat_timer_ticks;
    FanControl_Tick();
}

static void BlowerCtrlThread(void const *argument)
{
    (void)argument;
    for (;;)
    {
        runBlowerSpeedCtrl();
        ++blowerCtrlRuns;
    }
}

static void BlowerTestThread(void const *argument)
{
    (void)argument;
    /* Enable reception only after the queue and scheduler exist. */
    initCanReception();
    for (;;)
    {
        /* External version: never generate internal test traffic. */
        osDelay(200U);
    }
}

/* P2.5 is the on-board potentiometer; P4.3 LED is active low. */
static void AdcThread(void const *argument)
{
    uint32_t nextTick = osKernelGetTickCount();
    (void)argument;
    XMC_GPIO_SetOutputHigh(XMC_GPIO_PORT4, 3U);
    XMC_GPIO_SetMode(XMC_GPIO_PORT4, 3U, XMC_GPIO_MODE_OUTPUT_PUSH_PULL);
    for (;;)
    {
        ADC_MEASUREMENT_StartConversion(&ADC_MEASUREMENT_0);
        osDelay(1U); /* Block while the conversion completes. */
        adcDetailed = ADC_MEASUREMENT_GetDetailedResult(&ADC_MEASUREMENT_Channel_A_handle);
        if ((adcDetailed & VADC_G_RES_VF_Msk) != 0U)
        {
            adcRaw = (uint16_t)(adcDetailed & 0xFFFU);
            ++adcSamples;
            adcLedOn = (adcRaw >= 2048U) ? 1U : 0U;
            if (adcLedOn) XMC_GPIO_SetOutputLow(XMC_GPIO_PORT4, 3U);
            else XMC_GPIO_SetOutputHigh(XMC_GPIO_PORT4, 3U);
        }
        else { ++adcErrors; }
        nextTick += 500U;
        osDelayUntil(nextTick);
    }
}

int main(void)
{
    appInitStatus = DAVE_Init();
    if (appInitStatus != DAVE_STATUS_SUCCESS)
    {
        startupError = 1U;
        for (;;) { }
    }
    ExternalCan_Init();
    /* Set fan GPIO after DAVE and external CAN pin setup. */
    FanControl_Init();
    hvacQueueId = osMessageCreate(osMessageQ(HvacQueue), NULL);
    if (hvacQueueId == NULL)
    {
        startupError = 4U;
        for (;;) { }
    }
    blowerCtrlThreadId = osThreadCreate(osThread(BlowerCtrlThread), NULL);
    blowerTestThreadId = osThreadCreate(osThread(BlowerTestThread), NULL);
    if ((blowerCtrlThreadId == NULL) || (blowerTestThreadId == NULL))
    {
        startupError = 2U;
        for (;;) { }
    }
    adcThreadId = osThreadCreate(osThread(AdcThread), NULL);
    if (adcThreadId == NULL)
    {
        startupError = 5U;
        for (;;) { }
    }
    osKernelStart();
    startupError = 3U;
    for (;;) { }
}

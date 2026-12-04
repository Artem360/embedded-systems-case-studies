/* HVAC BCM Case Study 3 - RTOS experiment with blocking delays. */
#include "DAVE.h"
#include "BlowerSpeedCtrl.h"
#include "BlowerTest.h"
#include "CMSIS_RTOS/FREERTOS/Include1/cmsis_os.h"

volatile uint32_t g_stat_timer_ticks = 0U;
volatile uint32_t blowerCtrlRuns = 0U;
volatile uint32_t blowerTestRuns = 0U;
volatile uint32_t startupError = 0U;
volatile DAVE_STATUS_t appInitStatus;
osThreadId blowerCtrlThreadId;
osThreadId blowerTestThreadId;

static void BlowerCtrlThread(void const *argument);
static void BlowerTestThread(void const *argument);

/* CMSIS-RTOS v1 stack sizes are specified in bytes. */
osThreadDef(BlowerCtrlThread, osPriorityHigh, 1U, 1024U);
osThreadDef(BlowerTestThread, osPriorityNormal, 1U, 1024U);

/* TIMER_1 period is 100 us. */
void runtimeStatsISR(void)
{
    TIMER_ClearEvent(&TIMER_1);
    ++g_stat_timer_ticks;
}

static void BlowerCtrlThread(void const *argument)
{
    (void)argument;
    for (;;)
    {
        runBlowerSpeedCtrl();
        ++blowerCtrlRuns;
        osDelay(100U);
    }
}

static void BlowerTestThread(void const *argument)
{
    (void)argument;
    for (;;)
    {
        runBlowerTest();
        ++blowerTestRuns;
        osDelay(200U);
    }
}

int main(void)
{
    /* DAVE_Init initializes the CMSIS-RTOS kernel. */
    appInitStatus = DAVE_Init();
    if (appInitStatus != DAVE_STATUS_SUCCESS)
    {
        startupError = 1U;
        for (;;) { }
    }

    blowerCtrlThreadId = osThreadCreate(osThread(BlowerCtrlThread), NULL);
    blowerTestThreadId = osThreadCreate(osThread(BlowerTestThread), NULL);
    if ((blowerCtrlThreadId == NULL) || (blowerTestThreadId == NULL))
    {
        startupError = 2U;
        for (;;) { }
    }

    osKernelStart();
    startupError = 3U;
    for (;;) { }
}

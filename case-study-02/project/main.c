#include "DAVE.h"

#ifdef TESTMODE
#include "BlowerTest.h"

#define BLOWER_TEST_PERIOD_US 200000U

static uint32_t blowerTimerId = 0U;
static volatile uint32_t blowerTimerCalls = 0U;

static volatile uint32_t testTime_x100 = 0U;
static volatile uint32_t testMax_x100 = 0U;

static void blowerTestCallback(void *args)
{
    (void)args;

    blowerTimerCalls++;

    TIMER_Clear(&TIMER_0);

    runBlowerTest();

    testTime_x100 = TIMER_GetTime(&TIMER_0);

    if (testTime_x100 > testMax_x100)
    {
        testMax_x100 = testTime_x100;
    }
}
#endif /* TESTMODE */

int main(void)
{
    DAVE_STATUS_t status;

#ifdef TESTMODE
    SYSTIMER_STATUS_t timerStatus;
#endif

    status = DAVE_Init();

    if (status != DAVE_STATUS_SUCCESS)
    {
        XMC_DEBUG("DAVE initialization failed\n");

        while (1U)
        {
        }
    }

#ifndef TESTMODE
    /* Disable the test CAN node. Keep BcmNode active. */
    CAN_NODE_Disable(&TestNode);

    /* Stop the unused SysTick timer and its interrupt. */
    SysTick->CTRL = 0U;
    SysTick->VAL = 0U;

    /* Clear any pending SysTick interrupt. */
    SCB->ICSR = SCB_ICSR_PENDSTCLR_Msk;
#endif /* !TESTMODE */

#ifdef TESTMODE
    blowerTimerId = SYSTIMER_CreateTimer(
        BLOWER_TEST_PERIOD_US,
        SYSTIMER_MODE_PERIODIC,
        blowerTestCallback,
        NULL
    );

    if (blowerTimerId == 0U)
    {
        XMC_DEBUG("Software timer creation failed\n");

        while (1U)
        {
        }
    }

    timerStatus = SYSTIMER_StartTimer(blowerTimerId);

    if (timerStatus != SYSTIMER_STATUS_SUCCESS)
    {
        XMC_DEBUG("Software timer start failed\n");

        while (1U)
        {
        }
    }
#endif /* TESTMODE */

    while (1U)
    {
        /* Wait for the next interrupt.*/
        __WFI();
    }
}

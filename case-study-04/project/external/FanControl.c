#include "FanControl.h"
#ifndef FAN_HOST_TEST
#include "DAVE.h"
#define FAN_WRITE(on) do { if (on) XMC_GPIO_SetOutputHigh(XMC_GPIO_PORT1, 2U); \
    else XMC_GPIO_SetOutputLow(XMC_GPIO_PORT1, 2U); } while (0)
#else
#define FAN_WRITE(on) ((void)(on))
#endif

/* Set to 1 in the debugger only AFTER the driver and wiring are checked.
 * A command processed after arming is required; reset and timeout disarm. */
volatile uint32_t fanEnableRequest = 0U, fanArmed = 0U, fanTimedOut = 0U;
volatile uint32_t fanDutySteps = 0U, fanOutputHigh = 0U, fanTimerTicks = 0U;
volatile uint32_t fanLastRxTick = 0U, fanRxSeen = 0U;
static volatile uint32_t commandMailbox = 0U;
static uint32_t lastMailbox = 0U, enabledPreviously = 0U, pwmPhase = 0U;
static const uint8_t duty[8] = {0U, 3U, 6U, 9U, 11U, 14U, 17U, 20U};

void FanControl_Init(void)
{
    fanEnableRequest = fanArmed = fanTimedOut = 0U;
    fanDutySteps = fanOutputHigh = fanTimerTicks = 0U;
    fanLastRxTick = fanRxSeen = 0U;
    commandMailbox = lastMailbox = enabledPreviously = pwmPhase = 0U;
#ifndef FAN_HOST_TEST
    /* Preload low before selecting push-pull output. External 10 kohm
     * Gate-to-Source resistor also holds the MOSFET off during reset. */
    XMC_GPIO_SetOutputLow(XMC_GPIO_PORT1, 2U);
    XMC_GPIO_SetMode(XMC_GPIO_PORT1, 2U, XMC_GPIO_MODE_OUTPUT_PUSH_PULL);
#endif
}

void FanControl_Submit(uint8_t speed)
{
    /* One task writes one aligned 32-bit mailbox; the timer ISR reads it.
     * Invalid input is represented explicitly as an OFF request. */
    commandMailbox = ((commandMailbox + 0x100U) & 0xFFFFFF00U) |
                     ((speed <= 7U) ? (uint32_t)speed : 0xFFU);
}

void FanControl_Tick(void)
{
    uint32_t mailbox = commandMailbox;
    ++fanTimerTicks;
    if (fanEnableRequest != 1U)
    {
        fanArmed = 0U;
        fanDutySteps = 0U;
        enabledPreviously = 0U;
        lastMailbox = mailbox;
    }
    else if (enabledPreviously == 0U)
    {
        /* Discard any command that existed before this enable transition. */
        enabledPreviously = 1U;
        lastMailbox = mailbox;
        fanArmed = fanDutySteps = fanTimedOut = 0U;
    }
    else if (mailbox != lastMailbox)
    {
        uint32_t speed = mailbox & 0xFFU;
        lastMailbox = mailbox;
        if ((speed <= 7U) && (fanRxSeen != 0U) &&
            ((uint32_t)(fanTimerTicks - fanLastRxTick) < FAN_TIMEOUT_TICKS))
        {
            fanDutySteps = duty[speed];
            fanArmed = 1U;
        }
        else { fanEnableRequest = fanArmed = fanDutySteps = 0U; }
    }
    if ((fanArmed != 0U) &&
        ((uint32_t)(fanTimerTicks - fanLastRxTick) >= FAN_TIMEOUT_TICKS))
    {
        fanTimedOut = 1U;
        fanEnableRequest = fanArmed = fanDutySteps = 0U;
    }
    fanOutputHigh = ((fanArmed != 0U) && (pwmPhase < fanDutySteps)) ? 1U : 0U;
    FAN_WRITE(fanOutputHigh);
    if (++pwmPhase >= FAN_PWM_STEPS) pwmPhase = 0U;
}

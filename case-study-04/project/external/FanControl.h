#ifndef FAN_CONTROL_H
#define FAN_CONTROL_H
#include <stdint.h>
#define FAN_PWM_STEPS 20U
#define FAN_TIMEOUT_TICKS 10000U /* TIMER_1: nominal 100 us, 1 second */
extern volatile uint32_t fanEnableRequest, fanArmed, fanTimedOut;
extern volatile uint32_t fanDutySteps, fanOutputHigh, fanTimerTicks;
extern volatile uint32_t fanLastRxTick, fanRxSeen;
void FanControl_Init(void);
void FanControl_Submit(uint8_t speed);
void FanControl_Tick(void);
#endif

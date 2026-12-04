/*
 * main.c
 *
 *  Created on: 2026 Nov 04 13:18:43
 *  Author: savka
 */




#include "DAVE.h"                 //Declarations from DAVE Code Generation (includes SFR declaration)
#include "BlowerSpeedCtrl.h"
#include "BlowerTest.h"

/* TIMER_GetTime units: microseconds multiplied by 100. */
#define TIMER_PERIOD_X100 1000000U

static volatile uint32_t testTime_x100;
static volatile uint32_t testMax_x100 = 0U;

static volatile uint32_t ctrlTime_x100;
static volatile uint32_t ctrlMax_x100 = 0U;

static volatile uint32_t loopTime_x100;
static volatile uint32_t loopMax_x100 = 0U;

static uint32_t elapsedTime(uint32_t start, uint32_t end)
{
    if (end >= start)
    {
        return end - start;
    }

    return (TIMER_PERIOD_X100 - start) + end;
}
/**

 * @brief main() - Application entry point
 *
 * <b>Details of function</b><br>
 * This routine is the application entry point. It is invoked by the device startup code. It is responsible for
 * invoking the APP initialization dispatcher routine - DAVE_Init() and hosting the place-holder for user application
 * code.
 */

int main(void)
{
  DAVE_STATUS_t status;

  uint32_t t0;
  uint32_t t1;
  uint32_t t2;
  uint32_t previousLoopStart = 0U;
  bool havePreviousLoop = false;

  status = DAVE_Init(); /* Initialization of DAVE APPs  */

  if (status != DAVE_STATUS_SUCCESS)
  {
    /* Placeholder for error handler code. The while loop below can be replaced with an user error handler. */
    XMC_DEBUG("DAVE APPs initialization failed\n");

    while(1U)
    {

    }
  }

  /* Placeholder for user application code. The while loop below can be replaced with user application code. */
  while (1U)
  {
      t0 = TIMER_GetTime(&TIMER_0);

      runBlowerTest();

      t1 = TIMER_GetTime(&TIMER_0);

      runBlowerSpeedCtrl();

      t2 = TIMER_GetTime(&TIMER_0);

      testTime_x100 = elapsedTime(t0, t1);
      ctrlTime_x100 = elapsedTime(t1, t2);

      if (testTime_x100 > testMax_x100)
      {
          testMax_x100 = testTime_x100;
      }

      if (ctrlTime_x100 > ctrlMax_x100)
      {
          ctrlMax_x100 = ctrlTime_x100;
      }

      if (havePreviousLoop)
      {
          loopTime_x100 = elapsedTime(previousLoopStart, t0);

          if (loopTime_x100 > loopMax_x100)
          {
              loopMax_x100 = loopTime_x100;
          }
      }

      previousLoopStart = t0;
      havePreviousLoop = true;
  }
}

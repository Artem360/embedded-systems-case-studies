#include "DAVE.h"
#include "BlowerSpeedCtrl.h"

/* Received application data for monitoring. */
static volatile uint8_t inBlowerSpeedCmd = 0U;
static volatile uint32_t receivedMessages = 0U;
static volatile CAN_NODE_STATUS_t receiveStatus;
static volatile uint32_t blowerDuty_x100 = 0U;
static volatile PWM_STATUS_t pwmStatus;
static volatile uint32_t ctrlTime_x100 = 0U;
static volatile uint32_t ctrlMax_x100 = 0U;

static void displayBlowerSpeed(uint8_t speed)
{
    /* Bit 0 -> P4.0, active-low LED. */
    if ((speed & 0x01U) != 0U)
    {
        DIGITAL_IO_SetOutputLow(&DIGITAL_IO_0);
    }
    else
    {
        DIGITAL_IO_SetOutputHigh(&DIGITAL_IO_0);
    }

    /* Bit 1 -> P4.1, active-low LED. */
    if ((speed & 0x02U) != 0U)
    {
        DIGITAL_IO_SetOutputLow(&DIGITAL_IO_1);
    }
    else
    {
        DIGITAL_IO_SetOutputHigh(&DIGITAL_IO_1);
    }

    /* Bit 2 -> P4.2, active-low LED. */
    if ((speed & 0x04U) != 0U)
    {
        DIGITAL_IO_SetOutputLow(&DIGITAL_IO_2);
    }
    else
    {
        DIGITAL_IO_SetOutputHigh(&DIGITAL_IO_2);
    }
}

void runBlowerSpeedCtrl(void)
{
    uint32_t moStatus;
    uint8_t receivedSpeed;

    TIMER_Clear(&TIMER_0);

    moStatus = CAN_NODE_MO_GetStatus(
        BcmNode.lmobj_ptr[0]
    );

    if ((moStatus & XMC_CAN_MO_STATUS_RX_PENDING) != 0U)
    {
        CAN_NODE_MO_ClearStatus(
            BcmNode.lmobj_ptr[0],
            XMC_CAN_MO_RESET_STATUS_RX_PENDING
        );

        receiveStatus = CAN_NODE_MO_Receive(
            BcmNode.lmobj_ptr[0]
        );

        if (receiveStatus == CAN_NODE_STATUS_SUCCESS)
        {
            receivedSpeed =
                BcmNode_LMO_01_Config.mo_ptr->can_data_byte[6];

            if (receivedSpeed <= 7U)
            {
            	inBlowerSpeedCmd = receivedSpeed;

            	/* Convert speed 0-7 into duty cycle 0-100%. */
            	blowerDuty_x100 = ((uint32_t)receivedSpeed * 10000U) / 7U;

            	pwmStatus = PWM_SetDutyCycle(&PWM_0, inBlowerSpeedCmd * 1400);

            	displayBlowerSpeed(receivedSpeed);
            	receivedMessages++;
            }
        }

    }

    ctrlTime_x100 = TIMER_GetTime(&TIMER_0);

    if (ctrlTime_x100 > ctrlMax_x100)
    {
        ctrlMax_x100 = ctrlTime_x100;
    }
}

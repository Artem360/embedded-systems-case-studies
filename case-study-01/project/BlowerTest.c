#include "DAVE.h"
#include "BlowerTest.h"

/* Test inputs for the debugger or uC/Probe. */
static volatile uint8_t simBlowerSpeedCmd = 3U;
static volatile uint8_t sendRequest = 1U;

/* Last API results for monitoring. */
static volatile CAN_NODE_STATUS_t updateStatus;
static volatile CAN_NODE_STATUS_t transmitStatus;

void runBlowerTest(void)
{
    uint8_t txData[8] = {0U};

    if (sendRequest == 0U)
    {
        return;
    }

    /* Accept only valid blower speed settings. */
    if (simBlowerSpeedCmd > 7U)
    {
        return;
    }

    txData[6] = simBlowerSpeedCmd;

    updateStatus = CAN_NODE_MO_UpdateData(
        TestNode.lmobj_ptr[0],
        txData
    );

    if (updateStatus == CAN_NODE_STATUS_SUCCESS)
    {
        transmitStatus = CAN_NODE_MO_Transmit(
            TestNode.lmobj_ptr[0]
        );

        if (transmitStatus == CAN_NODE_STATUS_SUCCESS)
        {
            sendRequest = 0U;
        }
    }
}

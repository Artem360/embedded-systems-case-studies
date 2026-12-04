#include "DAVE.h"
#include "BlowerTest.h"
#include "CMSIS_RTOS/FREERTOS/Include1/cmsis_os.h"

extern osThreadId blowerCtrlThreadId;
volatile uint8_t simBlowerSpeedCmd = 3U;
volatile uint8_t simRawByte0 = 0x12U, simRawByte1 = 0x34U;
volatile uint8_t sendRequest = 1U, repeatTest = 1U;
/* Debugger-controlled fault injection, disabled after reset. */
volatile uint8_t testAllowInvalid = 0U, testPauseCtrl = 0U;
volatile uint8_t testCtrlPaused = 0U, testBurstRemaining = 0U;
volatile uint32_t testPauseStatus = 0U, testResumeStatus = 0U;
volatile uint32_t testFrames = 0U;
volatile CAN_NODE_STATUS_t updateStatus, transmitStatus;

void runBlowerTest(void)
{
    uint8_t txData[8] = {0U};
    if (testPauseCtrl && !testCtrlPaused)
    {
        testPauseStatus = (uint32_t)osThreadSuspend(blowerCtrlThreadId);
        if (testPauseStatus == 0U) testCtrlPaused = 1U;
    }
    else if (!testPauseCtrl && testCtrlPaused)
    {
        testResumeStatus = (uint32_t)osThreadResume(blowerCtrlThreadId);
        if (testResumeStatus == 0U) testCtrlPaused = 0U;
    }
    if (!sendRequest) return;
    if (testCtrlPaused && !testBurstRemaining) return;
    if ((simBlowerSpeedCmd > 7U) && !testAllowInvalid) return;
    txData[0] = simRawByte0;
    txData[1] = simRawByte1;
    txData[6] = simBlowerSpeedCmd;
    updateStatus = CAN_NODE_MO_UpdateData(TestNode.lmobj_ptr[0], txData);
    if (updateStatus == CAN_NODE_STATUS_SUCCESS)
    {
        transmitStatus = CAN_NODE_MO_Transmit(TestNode.lmobj_ptr[0]);
        if (transmitStatus == CAN_NODE_STATUS_SUCCESS)
        {
            ++testFrames;
            if (testCtrlPaused && testBurstRemaining) --testBurstRemaining;
            sendRequest = repeatTest;
        }
    }
}

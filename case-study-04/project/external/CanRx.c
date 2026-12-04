#include "DAVE.h"
#include "FanControl.h"
#include "CMSIS_RTOS/FREERTOS/Include1/cmsis_os.h"

extern osMessageQId hvacQueueId;
volatile uint32_t canRxInterrupts = 0U;
volatile uint32_t receivedMessages = 0U;
volatile uint32_t queuedMessages = 0U;
volatile uint32_t queueDrops = 0U;
volatile uint32_t invalidMessages = 0U;
volatile CAN_NODE_STATUS_t receiveStatus;
volatile osStatus queuePutStatus;

void initCanReception(void)
{
    XMC_CAN_MO_t *mo = BcmNode.lmobj_ptr[0]->mo_ptr;
    NVIC_DisableIRQ(IRQ1_IRQn);
    XMC_CAN_MO_SetEventNodePointer(mo, XMC_CAN_MO_POINTER_EVENT_RECEIVE, 1U);
    XMC_SCU_SetInterruptControl(1U, XMC_SCU_IRQCTRL_CAN0_SR1_IRQ1);
    NVIC_SetPriority(IRQ1_IRQn, 3U);
    NVIC_ClearPendingIRQ(IRQ1_IRQn);
    XMC_CAN_MO_EnableEvent(mo, XMC_CAN_MO_EVENT_RECEIVE);
    NVIC_EnableIRQ(IRQ1_IRQn);
}

void IRQ1_Handler(void)
{
    uint32_t message;
    uint8_t speed;
    ++canRxInterrupts;
    if ((CAN_NODE_MO_GetStatus(BcmNode.lmobj_ptr[0]) &
         XMC_CAN_MO_STATUS_RX_PENDING) == 0U) return;
    CAN_NODE_MO_ClearStatus(BcmNode.lmobj_ptr[0],
                           XMC_CAN_MO_RESET_STATUS_RX_PENDING);
    receiveStatus = CAN_NODE_MO_Receive(BcmNode.lmobj_ptr[0]);
    if (receiveStatus != CAN_NODE_STATUS_SUCCESS) return;
    ++receivedMessages;
    speed = BcmNode.lmobj_ptr[0]->mo_ptr->can_data_byte[6] & 0x0FU;
    if ((speed > 7U) || (BcmNode.lmobj_ptr[0]->mo_ptr->can_data_length != 8U))
    {
        ++invalidMessages;
        return;
    }
    /* Preserve two additional raw bytes; rig temperature mapping is unverified. */
    message = (uint32_t)speed |
        ((uint32_t)BcmNode.lmobj_ptr[0]->mo_ptr->can_data_byte[0] << 8U) |
        ((uint32_t)BcmNode.lmobj_ptr[0]->mo_ptr->can_data_byte[1] << 16U);
    queuePutStatus = osMessagePut(hvacQueueId, message, 0U);
    if (queuePutStatus == osOK)
    {
        fanLastRxTick = fanTimerTicks;
        fanRxSeen = 1U;
        ++queuedMessages;
    }
    else ++queueDrops;
}

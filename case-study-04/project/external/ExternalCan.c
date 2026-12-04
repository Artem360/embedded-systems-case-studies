#include "DAVE.h"
#include "ExternalCan.h"
volatile uint32_t externalCanConfigured = 0U;
void ExternalCan_Init(void)
{
    /* Physical transceiver on Boot Kit CPU-14A-V1 is wired to Node 1. */
    XMC_CAN_NODE_SetInitBit(CAN_NODE0); /* TestNode cannot send test frames. */
    XMC_CAN_NODE_SetInitBit(CAN_NODE1);
    XMC_CAN_NODE_EnableConfigurationChange(CAN_NODE1);
    XMC_CAN_NODE_DisableLoopBack(CAN_NODE1);
    XMC_CAN_NODE_SetReceiveInput(CAN_NODE1, XMC_CAN_NODE_RECEIVE_INPUT_RXDCC);
    XMC_GPIO_SetMode(XMC_GPIO_PORT4, 8U, XMC_GPIO_MODE_INPUT_TRISTATE);
    XMC_GPIO_SetOutputHigh(XMC_GPIO_PORT4, 9U);
    XMC_GPIO_SetMode(XMC_GPIO_PORT4, 9U, XMC_GPIO_MODE_OUTPUT_PUSH_PULL_ALT9);
    XMC_CAN_NODE_DisableConfigurationChange(CAN_NODE1);
    XMC_CAN_NODE_ResetInitBit(CAN_NODE1);
    externalCanConfigured = 1U;
}


#include "xparameters.h"
#include "xscugic.h"
#include "xil_exception.h"
#include "xil_io.h"
#include "xil_printf.h"

#define PWM_BASEADDR  0x43C00000U

#define PWM_CTRL      0x00U
#define PWM_PERIOD    0x04U
#define PWM_DUTY      0x08U
#define PWM_STATUS    0x0CU

#define PWM_ENABLE    (1U << 0)
#define PWM_IRQ_EN    (1U << 1)

// Zynq-7000: IRQ_F2P[0]
#define PWM_INTR_ID   61U

static XScuGic Gic;

volatile u32 interrupt_count = 0;

void PWM_ISR(void *CallbackRef)
{
    // Count the interrupt
    interrupt_count++;

    // Clear the period-done flag
    Xil_Out32(PWM_BASEADDR + PWM_STATUS, 1U);
}

int main(void)
{
    int Status;
    XScuGic_Config *GicConfig;

    xil_printf("\r\nPWM Interrupt Application\r\n");

    // 1. Initialize GIC
   GicConfig = XScuGic_LookupConfig(XPAR_XSCUGIC_0_BASEADDR);
    if (GicConfig == NULL)
        return XST_FAILURE;

    Status = XScuGic_CfgInitialize(
        &Gic,
        GicConfig,
        GicConfig->CpuBaseAddress
    );

    if (Status != XST_SUCCESS)
        return XST_FAILURE;

    // 2. Connect PWM ISR
    Status = XScuGic_Connect(
        &Gic,
        PWM_INTR_ID,
        (Xil_InterruptHandler)PWM_ISR,
        NULL
    );

    if (Status != XST_SUCCESS)
        return XST_FAILURE;

    // 3. Set interrupt priority and trigger type
    XScuGic_SetPriorityTriggerType(
        &Gic,
        PWM_INTR_ID,
        0xA0,
        0x01
    );

    // 4. Enable interrupt in GIC
    XScuGic_Enable(&Gic, PWM_INTR_ID);

    // 5. Enable CPU exceptions
    Xil_ExceptionInit();

    Xil_ExceptionRegisterHandler(
        XIL_EXCEPTION_ID_INT,
        (Xil_ExceptionHandler)XScuGic_InterruptHandler,
        &Gic
    );

    Xil_ExceptionEnable();

    // 6. Configure PWM
    Xil_Out32(PWM_BASEADDR + PWM_CTRL, 0U);

    Xil_Out32(PWM_BASEADDR + PWM_PERIOD, 100000U);

    Xil_Out32(PWM_BASEADDR + PWM_DUTY, 25000U);

    // Clear any old pending status
    Xil_Out32(PWM_BASEADDR + PWM_STATUS, 1U);

    // Enable PWM and its interrupt
    Xil_Out32(
        PWM_BASEADDR + PWM_CTRL,
        PWM_ENABLE | PWM_IRQ_EN
    );

    xil_printf("PWM enabled. Waiting for interrupts...\r\n");

    while (1)
    {
        if (interrupt_count >= 100U)
        {
            xil_printf("100 PWM interrupts received!\r\n");
            interrupt_count = 0;
        }
    }

    return 0;
}

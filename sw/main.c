#include "xparameters.h"
#include "xscugic.h"
#include "xil_exception.h"
#include "xil_io.h"
#include "xil_printf.h"

#define PWM_BASEADDR    0x43C00000U

#define PWM_CTRL        0x00U
#define PWM_PERIOD      0x04U
#define PWM_DUTY        0x08U
#define PWM_STATUS      0x0CU

#define PWM_ENABLE      (1U << 0)
#define PWM_IRQ_EN      (1U << 1)

#define PWM_INTR_ID     61U

#define PERIOD_CYCLES   100000U
#define DUTY_CYCLES     25000U

static XScuGic Gic;
static volatile u32 interrupt_count = 0;

static void PWM_ISR(void *CallbackRef)
{
    interrupt_count++;
    Xil_Out32(PWM_BASEADDR + PWM_STATUS, 1U);
}

static int setup_interrupts(void)
{
    XScuGic_Config *cfg;

    cfg = XScuGic_LookupConfig(XPAR_XSCUGIC_0_BASEADDR);
    if (cfg == NULL)
        return XST_FAILURE;

    if (XScuGic_CfgInitialize(&Gic, cfg, cfg->CpuBaseAddress) != XST_SUCCESS)
        return XST_FAILURE;

    if (XScuGic_Connect(&Gic, PWM_INTR_ID,
                        (Xil_InterruptHandler)PWM_ISR, NULL) != XST_SUCCESS)
        return XST_FAILURE;

    XScuGic_SetPriorityTriggerType(&Gic, PWM_INTR_ID, 0xA0, 0x01);
    XScuGic_Enable(&Gic, PWM_INTR_ID);

    Xil_ExceptionInit();
    Xil_ExceptionRegisterHandler(XIL_EXCEPTION_ID_INT,
        (Xil_ExceptionHandler)XScuGic_InterruptHandler, &Gic);
    Xil_ExceptionEnable();

    return XST_SUCCESS;
}

static void start_pwm(void)
{
    Xil_Out32(PWM_BASEADDR + PWM_CTRL, 0U);
    Xil_Out32(PWM_BASEADDR + PWM_PERIOD, PERIOD_CYCLES);
    Xil_Out32(PWM_BASEADDR + PWM_DUTY, DUTY_CYCLES);
    Xil_Out32(PWM_BASEADDR + PWM_STATUS, 1U);
    Xil_Out32(PWM_BASEADDR + PWM_CTRL, PWM_ENABLE | PWM_IRQ_EN);
}

int main(void)
{
    xil_printf("\r\nPWM interrupt test\r\n");

    if (setup_interrupts() != XST_SUCCESS) {
        xil_printf("Interrupt setup failed\r\n");
        return XST_FAILURE;
    }

    start_pwm();

    while (1) {
        if (interrupt_count >= 100U) {
            xil_printf("100 PWM periods done\r\n");
            interrupt_count = 0;
        }
    }
}

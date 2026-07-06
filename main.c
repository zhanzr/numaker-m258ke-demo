#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdlib.h>

#include "NuMicro.h"

#include "custom_def.h"
#include "utils.h"

#include "core_portme.h"

#if defined (__GNUC__) && !defined(__ARMCC_VERSION) && defined(OS_USE_SEMIHOSTING)
    extern void initialise_monitor_handles(void);
#endif

extern uint32_t SystemCoreClock;

extern uint32_t __Vectors;
extern uint32_t __INITIAL_SP;
extern uint32_t __STACK_LIMIT;

extern void portable_init(core_portable *p, int *argc, char *argv[]);
extern void portable_fini(core_portable *p);

/**
 *  @brief  Init system clock and I/O multi function .
 *  @param  None
 *  @return None
 */
void SYS_Init(void)
{
    /*---------------------------------------------------------------------------------------------------------*/
    /* Init System Clock                                                                                       */
    /*---------------------------------------------------------------------------------------------------------*/

    /* Unlock protected registers */
    SYS_UnlockReg();

    /* Enable Internal RC 12MHz clock */
    CLK_EnableXtalRC(CLK_PWRCTL_HIRCEN_Msk);

    /* Waiting for Internal RC clock ready */
    CLK_WaitClockReady(CLK_STATUS_HIRCSTB_Msk);

    /* Switch HCLK clock source to Internal RC and HCLK source divide 1 */
    CLK_SetHCLK(CLK_CLKSEL0_HCLKSEL_HIRC, CLK_CLKDIV0_HCLK(1));

    /* Enable UART clock */
    CLK_EnableModuleClock(UART0_MODULE);

    /* Select UART clock source from HIRC */
    CLK_SetModuleClock(UART0_MODULE, CLK_CLKSEL1_UART0SEL_HIRC, CLK_CLKDIV0_UART0(1));

    /* Update System Core Clock */
    /* User can use SystemCoreClockUpdate() to calculate SystemCoreClock. */
    SystemCoreClockUpdate();


    /*---------------------------------------------------------------------------------------------------------*/
    /* Init I/O Multi-function                                                                                 */
    /*---------------------------------------------------------------------------------------------------------*/
    Uart0DefaultMPF();

    /* Lock protected registers */
    SYS_LockReg();
}

void user_loop(void) {
	int8_t i8item;
	i8item = getchar();
	printf("%c\n", i8item);

	printf("CC: %s\n", COMPILER_NAME);		
	printf("%u Hz, %08X, CM:%d, FPU_USED:%d, SCU_IDCHIP:%08X\n",
				SystemCoreClock, SCB->CPUID,
				__CORTEX_M, __FPU_USED,
				SYS_ReadPDID());
	printf("Boot Mode:%u\n", SYS_GetResetSrc());
	printf("vector: %08X %08X %08X %08X %08X\n", (uint32_t)(&__Vectors), (uint32_t)(&__INITIAL_SP), (uint32_t)(&__STACK_LIMIT), (uint32_t)(&portable_init), (uint32_t)(&portable_fini));

	HAL_Delay(configTICK_RATE_HZ * 20);
}
	
/**
 *  @brief  main function.
 *  @param  None
 *  @return None
 */
int original_main(void) {
//int32_t main() {
    /*
    This sample code is used to show how to print message/getchar on IDE debug environment.

    To enable semihost in KEIL MDK or IAR Workbench
        User must define "DEBUG_ENABLE_SEMIHOST" constant when building sample code.
        If defined DEBUG_ENABLE_SEMIHOST = 1 or 2 and ICE connected, the message will output to ICE.
        If defined DEBUG_ENABLE_SEMIHOST = 1 and ICE off line, the message will re-direct to UART debug port.
        If defined DEBUG_ENABLE_SEMIHOST = 2 and ICE off line, no any debug message output.

        In KEIL MDK, user need to open "View->Serial Window->UART #1" windows in debug mode.
        In IAR Workbench, user need to open "View->Terminal I/O" in debug mode.

        NOTE1: Hardfault_Handler is used for semihost. User cannot overwrite it when using semihost.
           If it is necessary to process hardfault, user can append code to ProcessHardfault of retarget.c
        NOTE2: Semihost only works with Nuvoton NuLink ICE Dongle in debug mode.
        NOTE3: The message will output to debug port if Nuvoton NuLink ICE Dongle is not connected.


        Semihost On/Off | NuLink Connected | Output Path
        ==============================================================
          1         |         1        |  ICE
          1         |         0        |  UART Debug Port / NULL when DEBUG_ENABLE_SEMIHOST=2
          0         |         1        |  UART Debug Port
          0         |         0        |  UART Debug Port
        --------------------------------------------------------------

    To enable semihost in NuEclipse IDE
        1. Call initialise_monitor_handles() before calling printf
        2. User must define "OS_USE_SEMIHOSTING" constant when building sample code.
        3. Check "Enable ARM semihosting" is enabled in
           Debug Configuration->GDB Nuvoton Nu-Link Debugging->Startup

        If defined OS_USE_SEMIHOSTING, message will output to NuEclipse IDE console.
        If not defined OS_USE_SEMIHOSTING, message will output to UART debug port.
    */

    SYS_Init();

#if defined (__GNUC__) && !defined(__ARMCC_VERSION) && defined(OS_USE_SEMIHOSTING)
    initialise_monitor_handles();
#endif

		SysTick_Config(SystemCoreClock / configTICK_RATE_HZ);
		UART_Open(UART0, SERIAL_BAUDRATE);

		printf("\n Start SEMIHOST: %s %u\n", __VERSION__, SystemCoreClock);
		printf("CC: %s\n", COMPILER_NAME);		
		printf("%u Hz, %08X, CM:%d, FPU_USED:%d, SCU_IDCHIP:%08X\n",
						SystemCoreClock, SCB->CPUID,
						__CORTEX_M, __FPU_USED,
						SYS_ReadPDID());
		printf("Boot Mode:%u\n", SYS_GetResetSrc());
			printf("vector: %08X %08X %08X %08X %08X\n", (uint32_t)(&__Vectors), (uint32_t)(&__INITIAL_SP), (uint32_t)(&__STACK_LIMIT), (uint32_t)(&portable_init), (uint32_t)(&portable_fini));

//	while (1) {
//		user_loop();
//	}
}

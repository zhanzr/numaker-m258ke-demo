#include <stdio.h>

#include "NuMicro.h"

#include "custom_def.h"
#include "utils.h"

extern volatile uint32_t g_ticks;
extern volatile uint8_t g_tmp_uart_rx_buf;

extern int stdout_putchar (int ch);
	
void SysTick_Handler(void) {	
	g_ticks ++;
}

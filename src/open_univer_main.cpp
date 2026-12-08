/* Copyright (C) Noise Engineering
 * SPDX-License-Identifier: MIT
 */

#include <cstdint>

#include "ui_open_brd.h"
#include "ui_open_example.h"
#include <mcu/stm/f072/mcu_f072_isrv.h>
#include <mcu/stm/f072/mcu_f072_main.h>

using namespace lac;

using brd_t = ui_open_brd<ui_open_example>;

extern "C"
{
	int main();

	void irq_dma1_c23() {}
	void irq_dma1_c45() {}
	void irq_adc1() {}
	void irq_spi1() {}
	void irq_usart1()
	{ f072_board<brd_t>->irq_usart1(); }
	void irq_usart2()
	{ f072_board<brd_t>->irq_usart2(); }
	void irq_usart3_8()
	{ f072_board<brd_t>->irq_usart3_8(); }
	void irq_usb()
	{ f072_board<brd_t>->irq_usb(); }
	void irq_i2c1_ev() {}
	void irq_systick() {}
	void irq_tim3() {}
}

int main()
{ return f072_main<brd_t>(); }

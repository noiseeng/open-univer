/* Copyright (C) Noise Engineering
 * SPDX-License-Identifier: MIT
 */

#pragma once

#include "adr_f072.h"
#include "mcu_f072.h"
#include <bug/eabi.h>
#include <cstddef>
#include <cstdint>
#include <mcu/linker.h>
#include <utl/bug.h>

using namespace lac;

extern "C"
{
	void irq_dma1_c23();
	void irq_dma1_c45();
	void irq_adc1();
	void irq_spi1();
	void irq_usart1();
	void irq_usart2();
	void irq_usart3_8();
	void irq_usb();
	void irq_reset();
	void irq_i2c1_ev();
	void irq_systick();
	void irq_tim3();
}

uint32_t DEBUG_ACTIVE_ISR = 0;

static void irq_hardfault()
{
	auto *scb = lac::adr_f072::get_scb();

	DEBUG_ACTIVE_ISR = scb->ICSR & 511;

	if constexpr(!bug::is_build_ship())
	{
		bug::abort();
	}

	mcu_f072::reset();
}

static void irq_unused()
{
	auto *scb = lac::adr_f072::get_scb();

	DEBUG_ACTIVE_ISR = scb->ICSR & 511;

	if constexpr(!bug::is_build_ship())
	{
		bug::abort();
	}

	mcu_f072::reset();
}

using irq_type = void (*)();

irq_type g_pfnVectors[0x30] __attribute__((section(".isr_vector"), used)) = {
	(irq_type)&_estack,
	irq_reset,
	irq_hardfault, //nmi
	irq_hardfault, //hard fault
	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
	irq_unused, //SVC_Handler,
	NULL,
	NULL,
	irq_unused, //PendSV_Handler,
	irq_systick,
	irq_unused, //WWDG_IRQHandler,
	irq_unused, //PVD_VDDIO2_IRQHandler,
	irq_unused, //RTC_IRQHandler,
	irq_unused, //FLASH_IRQHandler,
	irq_unused, //RCC_CRS_IRQHandler,
	irq_unused, //EXTI0_1_IRQHandler,
	irq_unused, //EXTI2_3_IRQHandler,
	irq_unused, //EXTI4_15_IRQHandler,
	irq_unused, //TSC_IRQHandler,
	irq_unused, //DMA1_Channel1_IRQHandler,
	irq_dma1_c23,
	irq_dma1_c45,
	irq_adc1,
	irq_unused, //TIM1_BRK_UP_TRG_COM_IRQHandler,
	irq_unused, //TIM1_CC_IRQHandler,
	irq_unused, //TIM2_IRQHandler
	irq_tim3,
	NULL,
	NULL,
	irq_unused, //TIM14_IRQHandler,
	NULL,
	irq_unused, //TIM16_IRQHandler,
	irq_unused, //TIM17_IRQHandler,
	irq_i2c1_ev,
	NULL,
	irq_spi1,
	irq_unused, //SPI2_IRQHandler,
	irq_usart1,
	irq_usart2,
	irq_usart3_8,
	irq_unused, //CEC_CAN_IRQHandler,
	irq_usb,
};

void __attribute__((noreturn)) irq_reset()
{
	mcu_f072::try_dfu_boot();

	linker::init();

	mcu_f072::init();

	(void)main();

	for(;;)
		;
}

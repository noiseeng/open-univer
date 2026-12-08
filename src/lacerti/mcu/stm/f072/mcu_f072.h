/* Copyright (C) Noise Engineering
 * SPDX-License-Identifier: MIT
 */

#pragma once

#include "adr_f072.h"
#include "irq_f072.h"
#include "per_f072_rcc.h"
#include "reg_f072_rcc.h"
#include "reg_f072_syscfg.h"
#include <mcu/stm/f0/per_f0_dma.h>
#include <mcu/stm/f0/per_f0_flash.h>
#include <mcu/stm/f0/per_f0_tim.h>
#include <mcu/stm/f0/per_f0_usb.h>
#include <mcu/stm/f0/reg_f0_flash.h>
#include <utl/bug.h>

#include <mcu/arm/mcu_arm_v6m.h>
#include <mcu/arm/reg_cm0_scb.h>

#include <cstdint>

namespace lac
{
	struct mcu_f072 : adr_f072
	{
		using rcc_t		= per_f0_rcc<adr_f072::RCC, 0, 0>;
		using tim2_t	= per_f0_tim<mcu_f072, adr_f072::TIM2, rcc_t::HSI48HZ>;
		using flash_t	= per_f0_flash<mcu_f072, adr_f072::FLASH_R>;
		using adr_t		= adr_f072;
		using irq_t		= irq_f0;
		using usb_per_t = per_f0_usb<mcu_f072>;

		template <uint32_t port>
		static void enable_clock()
		{
			switch(port)
			{
				default: lac_assert(false); [[fallthrough]];
				case adr_t::I2C1: rcc_t::reg()->enable_i2c1(); break;
				case adr_t::I2C2: rcc_t::reg()->enable_i2c2(); break;
				case adr_t::USART1: rcc_t::reg()->enable_usart1(); break;
				case adr_t::USART2: rcc_t::reg()->enable_usart2(); break;
				case adr_t::USART3: rcc_t::reg()->enable_usart3(); break;
				case adr_t::USART4: rcc_t::reg()->enable_usart4(); break;
				case adr_t::SPI1: rcc_t::reg()->enable_spi1(); break;
				case adr_t::SPI2: rcc_t::reg()->enable_spi2(); break;
				case adr_t::TIM1: rcc_t::reg()->enable_tim1(); break;
				case adr_t::TIM2: rcc_t::reg()->enable_tim2(); break;
				case adr_t::TIM3: rcc_t::reg()->enable_tim3(); break;
				case adr_t::TIM14: rcc_t::reg()->enable_tim14(); break;
				case adr_t::TIM16: rcc_t::reg()->enable_tim16(); break;
				case adr_t::TIM17: rcc_t::reg()->enable_tim17(); break;
				case adr_t::ADC1: rcc_t::reg()->enable_adc(); break;
				case adr_t::DMA1: rcc_t::reg()->enable_dma1(); break;
			};
		}

		template <uint32_t port>
		static uint32_t get_uart_hz()
		{
			switch(port)
			{
				default: lac_assert(false); [[fallthrough]];
				case adr_t::USART1: return rcc_t::get_hz_usart1();
				case adr_t::USART2: return rcc_t::get_hz_usart2();
				case adr_t::USART3: return rcc_t::get_hz_usart3();
				case adr_t::USART4: return rcc_t::get_hz_usart4();
			};
		}

		template <uint32_t port>
		static uint32_t get_i2c_hz()
		{
			switch(port)
			{
				default: lac_assert(false); [[fallthrough]];
				case adr_t::I2C1: return rcc_t::get_hz_i2c1();
				case adr_t::I2C2: return rcc_t::get_hz_pclk();
			};
		}

		consteval static f0_dma_channel get_i2c_dma_req_tx(uint32_t port)
		{
			switch(port)
			{
				default: lac_assert(false); return F0_DMA_CHAN_INVALID;
				case adr_t::I2C1: return F0_DMA_CHAN_2;
				case adr_t::I2C2: return F0_DMA_CHAN_4;
			};
		}

		consteval static f0_dma_channel get_dma_req_tx(uint32_t port)
		{
			switch(port)
			{
				default: lac_assert(false); return F0_DMA_CHAN_INVALID;
				case adr_t::USART1: return F0_DMA_CHAN_2;
				case adr_t::USART2: return F0_DMA_CHAN_4;
				case adr_t::USART3:
				case adr_t::USART4: return F0_DMA_CHAN_7;
			};
		}

		consteval static f0_dma_channel get_dma_req_rx(uint32_t port)
		{
			switch(port)
			{
				default: lac_assert(false); return F0_DMA_CHAN_INVALID;
				case adr_t::USART1: return F0_DMA_CHAN_3;
				case adr_t::USART2: return F0_DMA_CHAN_5;
				case adr_t::USART3:
				case adr_t::USART4: return F0_DMA_CHAN_6;
			};
		}

		consteval static irq_f0 get_usart_irq(uint32_t port)
		{
			switch(port)
			{
				default: lac_assert(false); return IRQ_USART1;
				case adr_t::USART1: return IRQ_USART1;
				case adr_t::USART2: return IRQ_USART2;
				case adr_t::USART3:
				case adr_t::USART4: return IRQ_USART3_8;
			};
		}

		consteval static f0_dma_channel get_spi_dma_req_tx(uint32_t port)
		{
			switch(port)
			{
				default: lac_assert(false); return F0_DMA_CHAN_INVALID;
				case adr_t::SPI1: return F0_DMA_CHAN_3;
				case adr_t::SPI2: return F0_DMA_CHAN_5;
			};
		}

		consteval static f0_dma_channel get_spi_dma_req_rx(uint32_t port)
		{
			switch(port)
			{
				default: lac_assert(false); return F0_DMA_CHAN_INVALID;
				case adr_t::SPI1: return F0_DMA_CHAN_2;
				case adr_t::SPI2: return F0_DMA_CHAN_4;
			};
		}

		consteval static irq_f0 get_tim_irq(uint32_t port)
		{
			switch(port)
			{
				default: lac_assert(false); return IRQ_USART1;
				case adr_t::TIM1: return IRQ_TIM1_CC;
				case adr_t::TIM2: return IRQ_TIM2;
				case adr_t::TIM3: return IRQ_TIM3;
				case adr_t::TIM14: return IRQ_TIM14;
				case adr_t::TIM16: return IRQ_TIM16;
				case adr_t::TIM17: return IRQ_TIM17;
			};
		}

		const static uint32_t CLK_HZ = rcc_t::HSI48HZ;

		static void init()
		{
			flash_t::reg()->init();
			rcc_t::reg()->enable_hsi48();
			rcc_t::reg()->set_hsi48();
			tim2_t::freerun();
			get_rcc()->enable_gpio_all();
		}

		mcu_f072() { init(); }

		static uint32_t* get_dfu_flag() { return (uint32_t*)0x20000000; }

		constexpr static uint32_t DFU_KEY = 0xFEEDBEEF;

		using dfu_main_t = void (*)();

		static void dfu_reboot()
		{
			uint32_t* flag = get_dfu_flag();
			*flag		   = DFU_KEY;
			reset();
		}

		static bool is_dfu_boot()
		{
			uint32_t* flag = get_dfu_flag();
			return *flag == DFU_KEY;
		}

		template <class value_t>
		constexpr static value_t* get_system_memory(uint32_t ofs = 0)
		{ return (value_t*)(0x1fffC800 + ofs); }

		static inline void set_msp(uint32_t top) { asm("MSR msp, %0" : : "r"(top) :); }

		static void map_vectors_to_flash()
		{
			get_rcc()->enable_syscfg();
			reg_f0_syscfg::CFGR_MEM_MODE::set(get_syscfg()->CFGR1, 0);
		}

		static void try_dfu_boot()
		{
			if(is_dfu_boot())
			{
				set_msp(*get_system_memory<uint32_t>(0));

				get_system_memory<dfu_main_t>(4)[0]();
			}
		}

		static void reset() { get_scb()->reset(); }
	};

	static_assert(mcu_f072::get_dma_req_tx(adr_f072::USART1) == F0_DMA_CHAN_2);
	static_assert(mcu_f072::get_dma_req_tx(adr_f072::USART2) == F0_DMA_CHAN_4);
	static_assert(mcu_f072::get_dma_req_tx(adr_f072::USART3) == F0_DMA_CHAN_7);
	static_assert(mcu_f072::get_dma_req_tx(adr_f072::USART4) == F0_DMA_CHAN_7);
	static_assert(mcu_f072::get_dma_req_rx(adr_f072::USART1) == F0_DMA_CHAN_3);
	static_assert(mcu_f072::get_dma_req_rx(adr_f072::USART2) == F0_DMA_CHAN_5);
	static_assert(mcu_f072::get_dma_req_rx(adr_f072::USART3) == F0_DMA_CHAN_6);
	static_assert(mcu_f072::get_dma_req_rx(adr_f072::USART4) == F0_DMA_CHAN_6);
	static_assert(mcu_f072::get_usart_irq(adr_f072::USART1) == IRQ_USART1);
	static_assert(mcu_f072::get_usart_irq(adr_f072::USART2) == IRQ_USART2);
	static_assert(mcu_f072::get_usart_irq(adr_f072::USART3) == IRQ_USART3_8);
	static_assert(mcu_f072::get_usart_irq(adr_f072::USART4) == IRQ_USART3_8);
	static_assert(mcu_f072::get_i2c_dma_req_tx(adr_f072::I2C1) == F0_DMA_CHAN_2);
	static_assert(mcu_f072::get_i2c_dma_req_tx(adr_f072::I2C2) == F0_DMA_CHAN_4);
	static_assert(mcu_f072::get_spi_dma_req_tx(adr_f072::SPI1) == F0_DMA_CHAN_3);
	static_assert(mcu_f072::get_spi_dma_req_tx(adr_f072::SPI2) == F0_DMA_CHAN_5);
	static_assert(mcu_f072::get_spi_dma_req_rx(adr_f072::SPI1) == F0_DMA_CHAN_2);
	static_assert(mcu_f072::get_spi_dma_req_rx(adr_f072::SPI2) == F0_DMA_CHAN_4);
	static_assert(mcu_f072::get_tim_irq(adr_f072::TIM1) == IRQ_TIM1_CC);
	static_assert(mcu_f072::get_tim_irq(adr_f072::TIM2) == IRQ_TIM2);
	static_assert(mcu_f072::get_tim_irq(adr_f072::TIM3) == IRQ_TIM3);
	static_assert(mcu_f072::get_tim_irq(adr_f072::TIM14) == IRQ_TIM14);
	static_assert(mcu_f072::get_tim_irq(adr_f072::TIM16) == IRQ_TIM16);
	static_assert(mcu_f072::get_tim_irq(adr_f072::TIM17) == IRQ_TIM17);
} // namespace lac
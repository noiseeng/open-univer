/* Copyright (C) Noise Engineering
 * SPDX-License-Identifier: MIT
 */

#pragma once
#include <cstdint>
#include <utl/bitfield.h>
#include <utl/bitflag.h>

namespace lac
{
	struct reg_f0_syscfg
	{
		volatile uint32_t CFGR1;
		volatile uint32_t EXTICR1;
		volatile uint32_t EXTICR2;
		volatile uint32_t EXTICR3;
		volatile uint32_t EXTICR4;
		volatile uint32_t CFGR2;
		volatile uint32_t ITLINE0;
		volatile uint32_t ITLINE1;
		volatile uint32_t ITLINE2;
		volatile uint32_t ITLINE3;
		volatile uint32_t ITLINE4;
		volatile uint32_t ITLINE5;
		volatile uint32_t ITLINE6;
		volatile uint32_t ITLINE7;
		volatile uint32_t ITLINE8;
		volatile uint32_t ITLINE9;
		volatile uint32_t ITLINE10;
		volatile uint32_t ITLINE11;
		volatile uint32_t ITLINE12;
		volatile uint32_t ITLINE13;
		volatile uint32_t ITLINE14;
		volatile uint32_t ITLINE15;
		volatile uint32_t ITLINE16;
		volatile uint32_t ITLINE17;
		volatile uint32_t ITLINE18;
		volatile uint32_t ITLINE19;
		volatile uint32_t ITLINE20;
		volatile uint32_t ITLINE21;
		volatile uint32_t ITLINE22;
		volatile uint32_t ITLINE23;
		volatile uint32_t ITLINE24;
		volatile uint32_t ITLINE25;
		volatile uint32_t ITLINE26;
		volatile uint32_t ITLINE27;
		volatile uint32_t ITLINE28;
		volatile uint32_t ITLINE29;
		volatile uint32_t ITLINE30;

		using CFGR_MEM_MODE			 = bitfield<0, 2>;
		using CFGR_PA11_PA12_RMP	 = bitflag<4>;
		using CFGR_IR_MOD			 = bitfield<6, 2>;
		using CFGR_ADC_DMA_RMP		 = bitflag<8>;
		using CFGR_USART1_TX_DMA_RMP = bitflag<9>;
		using CFGR_USART1_RX_DMA_RMP = bitflag<10>;
		using CFGR_TIM16_DMA_RMP	 = bitflag<11>;
		using CFGR_TIM17_DMA_RMP	 = bitflag<12>;
		using CFGR_TIM16_DMA_RMP2	 = bitflag<13>;
		using CFGR_TIM17_DMA_RMP2	 = bitflag<14>;

		using EXTICR1_EXTI0 = bitfield<0, 4>;
		using EXTICR1_EXTI1 = bitfield<4, 4>;
		using EXTICR1_EXTI2 = bitfield<8, 4>;
		using EXTICR1_EXTI3 = bitfield<12, 4>;

		using EXTICR2_EXTI4 = bitfield<0, 4>;
		using EXTICR2_EXTI5 = bitfield<4, 4>;
		using EXTICR2_EXTI6 = bitfield<8, 4>;
		using EXTICR2_EXTI7 = bitfield<12, 4>;

		using EXTICR3_EXTI8	 = bitfield<0, 4>;
		using EXTICR3_EXTI9	 = bitfield<4, 4>;
		using EXTICR3_EXTI10 = bitfield<8, 4>;
		using EXTICR3_EXTI11 = bitfield<12, 4>;

		using EXTICR4_EXTI12 = bitfield<0, 4>;
		using EXTICR4_EXTI13 = bitfield<4, 4>;
		using EXTICR4_EXTI14 = bitfield<8, 4>;
		using EXTICR4_EXTI15 = bitfield<12, 4>;

		using CFGR2_LOCKUP_LOCK		 = bitflag<0>;
		using CFGR2_SRAM_PARITY_LOCK = bitflag<1>;
		using CFGR2_PVD_LOCK		 = bitflag<2>;
		using CFGR2_SRAM_PEF		 = bitflag<8>;

		using ITLINE0_WWDG = bitflag<0>;

		using ITLINE1_PVDOUT = bitflag<0>;
		using ITLINE1_VDDIO2 = bitflag<1>;

		using ITLINE2_RTC_WAKEUP = bitflag<0>;
		using ITLINE2_RTC_TSTAMP = bitflag<1>;
		using ITLINE2_RTC_ALRA	 = bitflag<2>;

		using ITLINE3_FLASH_ITF = bitflag<0>;

		using ITLINE4_RCC = bitflag<0>;
		using ITLINE4_CRS = bitflag<1>;

		using ITLINE5_EXTI0 = bitflag<0>;
		using ITLINE5_EXTI1 = bitflag<1>;

		using ITLINE6_EXTI2 = bitflag<0>;
		using ITLINE6_EXTI3 = bitflag<1>;

		using ITLINE7_EXTI4	 = bitflag<0>;
		using ITLINE7_EXTI5	 = bitflag<1>;
		using ITLINE7_EXTI6	 = bitflag<2>;
		using ITLINE7_EXTI7	 = bitflag<3>;
		using ITLINE7_EXTI8	 = bitflag<4>;
		using ITLINE7_EXTI9	 = bitflag<5>;
		using ITLINE7_EXTI10 = bitflag<6>;
		using ITLINE7_EXTI11 = bitflag<7>;
		using ITLINE7_EXTI12 = bitflag<8>;
		using ITLINE7_EXTI13 = bitflag<9>;
		using ITLINE7_EXTI14 = bitflag<10>;
		using ITLINE7_EXTI15 = bitflag<11>;

		using ITLINE8_TCS_MCE = bitflag<0>;
		using ITLINE8_TCS_EOA = bitflag<1>;

		using ITLINE9_DMA1_CH1 = bitflag<0>;

		using ITLINE10_DMA1_CH2 = bitflag<0>;
		using ITLINE10_DMA1_CH3 = bitflag<1>;
		using ITLINE10_DMA2_CH1 = bitflag<2>;
		using ITLINE10_DMA2_CH2 = bitflag<3>;

		using ITLINE11_DMA1_CH4 = bitflag<0>;
		using ITLINE11_DMA1_CH5 = bitflag<1>;
		using ITLINE11_DMA1_CH6 = bitflag<2>;
		using ITLINE11_DMA1_CH7 = bitflag<3>;
		using ITLINE11_DMA2_CH3 = bitflag<4>;
		using ITLINE11_DMA2_CH4 = bitflag<5>;
		using ITLINE11_DMA2_CH5 = bitflag<6>;

		using ITLINE12_ADC	 = bitflag<0>;
		using ITLINE12_COMP1 = bitflag<1>;
		using ITLINE12_COMP2 = bitflag<2>;

		using ITLINE13_TIM1_CCU = bitflag<0>;
		using ITLINE13_TIM1_TRG = bitflag<1>;
		using ITLINE13_TIM1_UPD = bitflag<2>;
		using ITLINE13_TIM1_BRK = bitflag<3>;

		using ITLINE14_TIM1_CC = bitflag<0>;

		using ITLINE15_TIM2 = bitflag<0>;

		using ITLINE16_TIM3 = bitflag<0>;

		using ITLINE17_TIM6 = bitflag<0>;
		using ITLINE17_DAC	= bitflag<1>;

		using ITLINE18_TIM7 = bitflag<0>;

		using ITLINE19_TIM14 = bitflag<0>;

		using ITLINE20_TIM15 = bitflag<0>;

		using ITLINE21_TIM16 = bitflag<0>;

		using ITLINE22_TIM17 = bitflag<0>;

		using ITLINE23_I2C1 = bitflag<0>;

		using ITLINE24_I2C2 = bitflag<0>;

		using ITLINE25_SPI1 = bitflag<0>;

		using ITLINE26_SPI2 = bitflag<0>;

		using ITLINE27_USART1 = bitflag<0>;

		using ITLINE28_USART2 = bitflag<0>;

		using INLINE29_USART3 = bitflag<0>;
		using INLINE29_USART4 = bitflag<1>;
		using INLINE29_USART5 = bitflag<2>;
		using INLINE29_USART6 = bitflag<3>;
		using INLINE29_USART7 = bitflag<4>;
		using INLINE29_USART8 = bitflag<5>;

		using INLINE30_CEC = bitflag<0>;
		using INLINE30_CAN = bitflag<1>;

		void dma_remap_usart1()
		{
			CFGR_USART1_RX_DMA_RMP::set(CFGR1);
			CFGR_USART1_TX_DMA_RMP::set(CFGR1);
		}
	};

} // namespace lac
/* Copyright (C) Noise Engineering
 * SPDX-License-Identifier: MIT
 */

#pragma once
#include <cstdint>

#include "reg_f072_rcc.h"
#include "reg_f072_syscfg.h"
#include <mcu/arm/adr_v6m.h>
#include <mcu/stm/f0/reg_f0_crs.h>
#include <mcu/stm/f0/reg_f0_dbgmcu.h>
#include <mcu/stm/f0/reg_f0_flash.h>
#include <mcu/stm/f0/reg_f0_pwr.h>
#include <mcu/stm/f0/reg_f0_usb_pma.h>
#include <mcu/stm/stm32/reg_uuid.h>

namespace lac
{
	struct adr_f072 : adr_v6m
	{
		const static uint32_t FLASH		= 0x08000000;
		const static uint32_t FLASH_END = 0x08007FFF;
		const static uint32_t SRAM		= 0x20000000;
		const static uint32_t PERIPH	= 0x40000000;

		const static uint32_t APBPERIPH	 = 0x40000000;
		const static uint32_t AHBPERIPH	 = 0x40020000;
		const static uint32_t AHB2PERIPH = 0x48000000;

		const static uint32_t TIM2	  = 0x40000000;
		const static uint32_t TIM3	  = 0x40000400;
		const static uint32_t TIM14	  = 0x40002000;
		const static uint32_t RTC	  = 0x40002800;
		const static uint32_t WWDG	  = 0x40002C00;
		const static uint32_t IWDG	  = 0x40003000;
		const static uint32_t SPI2	  = 0x40003800;
		const static uint32_t USART2  = 0x40004400;
		const static uint32_t USART3  = 0x40004800;
		const static uint32_t USART4  = 0x40004C00;
		const static uint32_t I2C1	  = 0x40005400;
		const static uint32_t I2C2	  = 0x40005800;
		const static uint32_t USB	  = 0x40005C00;
		const static uint32_t USB_PMA = 0x40006000;
		const static uint32_t CAN	  = 0x40006400;
		const static uint32_t CRS	  = 0x40006C00;
		const static uint32_t PWR	  = 0x40007000;
		const static uint32_t DAC	  = 0x40007400;
		const static uint32_t CEC	  = 0x40007800;

		const static uint32_t SYSCFG = 0x40010000;
		const static uint32_t COMP	 = 0x4001001C;
		const static uint32_t EXTI	 = 0x40010400;
		const static uint32_t ADC1	 = 0x40012400;
		const static uint32_t ADC	 = 0x40012708;
		const static uint32_t TIM1	 = 0x40012C00;
		const static uint32_t SPI1	 = 0x40013000;
		const static uint32_t USART1 = 0x40013800;
		const static uint32_t TIM15	 = 0x40014000;
		const static uint32_t TIM16	 = 0x40014400;
		const static uint32_t TIM17	 = 0x40014800;
		const static uint32_t DBGMCU = 0x40015800;

		const static uint32_t DMA1			= 0x40020000;
		const static uint32_t DMA1_CHANNEL1 = 0x40020008;
		const static uint32_t DMA1_CHANNEL2 = 0x4002001C;
		const static uint32_t DMA1_CHANNEL3 = 0x40020030;
		const static uint32_t DMA1_CHANNEL4 = 0x40020044;
		const static uint32_t DMA1_CHANNEL5 = 0x40020058;
		const static uint32_t DMA1_CHANNEL6 = 0x4002006C;
		const static uint32_t DMA1_CHANNEL7 = 0x40020080;

		const static uint32_t RCC		= 0x40021000;
		const static uint32_t FLASH_R	= 0x40022000;
		const static uint32_t OB		= 0x1FFFF800;
		const static uint32_t FLASHSIZE = 0x1FFFF7CC;
		const static uint32_t UID		= 0x1FFFF7AC;
		const static uint32_t CRC		= 0x40023000;
		const static uint32_t TSC		= 0x40024000;

		const static uint32_t GPIOA = 0x48000000;
		const static uint32_t GPIOB = 0x48000400;
		const static uint32_t GPIOC = 0x48000800;
		const static uint32_t GPIOD = 0x48000C00;
		const static uint32_t GPIOE = 0x48001000;
		const static uint32_t GPIOF = 0x48001400;

		static reg_uuid*		 get_uuid() { return (reg_uuid*)UID; }
		static reg_f0_rcc*		 get_rcc() { return (reg_f0_rcc*)RCC; }
		static reg_f0_dbgmcu*	 get_dbgmcu() { return (reg_f0_dbgmcu*)DBGMCU; }
		static reg_f0_flash*	 get_flash() { return (reg_f0_flash*)FLASH_R; }
		static reg_f0_syscfg*	 get_syscfg() { return (reg_f0_syscfg*)SYSCFG; }
		static reg_f0_pwr*		 get_pwr() { return (reg_f0_pwr*)PWR; }
		static reg_f0_crs*		 get_crs() { return (reg_f0_crs*)CRS; }
		static reg_f0_usb_pma*	 get_usb_pma() { return (reg_f0_usb_pma*)USB_PMA; }
		static volatile uint8_t* get_usb_raw() { return (volatile uint8_t*)adr_f072::USB_PMA; }
	};

} // namespace lac
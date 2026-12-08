/* Copyright (C) Noise Engineering
 * SPDX-License-Identifier: MIT
 */

#pragma once
#include "reg_f072_rcc.h"
#include <cstdint>
#include <utl/bug.h>

namespace lac
{
	template <uint32_t base, uint32_t HSEHZ = 0, uint32_t LSEHZ = 0>
	struct per_f0_rcc
	{
		static reg_f0_rcc* reg() { return (reg_f0_rcc*)base; }

		const static uint32_t HSI48HZ = 48000000;
		const static uint32_t HSI14HZ = 14000000;
		const static uint32_t HSI8HZ  = 8000000;
		const static uint32_t LSIHZ	  = 40000;

		constexpr static uint32_t get_hz_hse() { return HSEHZ; }
		constexpr static uint32_t get_hz_lse() { return LSEHZ; }
		constexpr static uint32_t get_hz_lsi() { return LSIHZ; }
		constexpr static uint32_t get_hz_hsi() { return HSI8HZ; }
		constexpr static uint32_t get_hz_hsi48() { return HSI48HZ; }
		constexpr static uint32_t get_hz_hsi14() { return HSI14HZ; }
		constexpr static uint32_t get_hz_adc() { return get_hz_hsi14(); }

		static uint32_t get_hz_pll()
		{
			uint32_t hz_in = 0;

			switch(reg()->get_src_pll())
			{
				case reg_f0_rcc::SRC_PLL_HSI: hz_in = get_hz_hsi(); break;
				case reg_f0_rcc::SRC_PLL_HSE: hz_in = get_hz_hse(); break;
				case reg_f0_rcc::SRC_PLL_HS48: hz_in = get_hz_hsi48(); break;
			}

			return (hz_in / reg()->get_pll_div()) * reg()->get_pll_mul();
		}

		static uint32_t get_hz_sys()
		{
			switch(reg()->get_src_sys())
			{
				case reg_f0_rcc::SRC_SYS_HSI: return get_hz_hsi();
				case reg_f0_rcc::SRC_SYS_HSI48: return get_hz_hsi48();
				case reg_f0_rcc::SRC_SYS_HSE: return get_hz_hse();
				case reg_f0_rcc::SRC_SYS_PLL: return get_hz_pll();
				default: lac_assert(false); return 0;
			}
		}

		static uint32_t get_hz_apb1_timer() { return get_hz_pclk(); }

		static uint32_t get_hz_pclk() { return get_hz_hclk() >> reg()->get_apb_shift(); }

		static uint32_t get_hz_fclk() { return get_hz_hclk(); }

		static uint32_t get_hz_systimer() { return get_hz_hclk(); }

		static uint32_t get_hz_hclk() { return get_hz_sys() >> reg()->get_ahb_shift(); }

		static uint32_t get_hz_i2s1() { return get_hz_sys(); }

		static uint32_t get_hz_i2c1()
		{
			switch(reg()->get_src_i2c1())
			{
				case reg_f0_rcc::SRC_I2C1_HSI: return get_hz_hsi();
				case reg_f0_rcc::SRC_I2C1_SYS: return get_hz_sys();
				default: lac_assert(false); return 0;
			}
		}

		static uint32_t get_hz_usart1()
		{
			switch(reg()->get_src_usart1())
			{
				default: lac_assert(false);
				//falls through
				case reg_f0_rcc::SRC_USART_SYS: return get_hz_sys();
				case reg_f0_rcc::SRC_USART_HSI: return get_hz_hsi();
				case reg_f0_rcc::SRC_USART_LSE: return get_hz_lse();
				case reg_f0_rcc::SRC_USART_PCLK: return get_hz_pclk();
			}
		}

		static uint32_t get_hz_usart2()
		{
			switch(reg()->get_src_usart2())
			{
				default: lac_assert(false);
				//falls through
				case reg_f0_rcc::SRC_USART_SYS: return get_hz_sys();
				case reg_f0_rcc::SRC_USART_HSI: return get_hz_hsi();
				case reg_f0_rcc::SRC_USART_LSE: return get_hz_lse();
				case reg_f0_rcc::SRC_USART_PCLK: return get_hz_pclk();
			}
		}

		static uint32_t get_hz_usart3()
		{
			switch(reg()->get_src_usart3())
			{
				default: lac_assert(false);
				//falls through
				case reg_f0_rcc::SRC_USART_SYS: return get_hz_sys();
				case reg_f0_rcc::SRC_USART_HSI: return get_hz_hsi();
				case reg_f0_rcc::SRC_USART_LSE: return get_hz_lse();
				case reg_f0_rcc::SRC_USART_PCLK: return get_hz_pclk();
			}
		}

		static uint32_t get_hz_usart4()
		{
			switch(reg()->get_src_usart4())
			{
				default: lac_assert(false);
				//falls through
				case reg_f0_rcc::SRC_USART_SYS: return get_hz_sys();
				case reg_f0_rcc::SRC_USART_HSI: return get_hz_hsi();
				case reg_f0_rcc::SRC_USART_LSE: return get_hz_lse();
				case reg_f0_rcc::SRC_USART_PCLK: return get_hz_pclk();
			}
		}

		static uint32_t get_hz_usb()
		{
			switch(reg()->get_src_usb())
			{
				case reg_f0_rcc::SRC_USB_PLL: return get_hz_pll();
				case reg_f0_rcc::SRC_USB_HSI48: return get_hz_hsi48();
			}
		}

		static uint32_t get_hz_cec()
		{
			switch(reg()->get_src_cec())
			{
				case reg_f0_rcc::SRC_CEC_HSI: return get_hz_hsi() / 244;
				case reg_f0_rcc::SRC_CEC_LSE: return get_hz_lse();
			}
		}

		static uint32_t get_hz_mco_pre()
		{
			switch(reg()->get_src_mco())
			{
				case reg_f0_rcc::SRC_MCO_PLL: return get_hz_pll() >> reg()->get_mco_pll_shift();
				case reg_f0_rcc::SRC_MCO_HSI: return get_hz_hsi();
				case reg_f0_rcc::SRC_MCO_HSI48: return get_hz_hsi48();
				case reg_f0_rcc::SRC_MCO_HSI14: return get_hz_hsi14();
				case reg_f0_rcc::SRC_MCO_HSE: return get_hz_hse();
				case reg_f0_rcc::SRC_MCO_LSI: return get_hz_lsi();
				case reg_f0_rcc::SRC_MCO_LSE: return get_hz_lse();
				case reg_f0_rcc::SRC_MCO_SYS: return get_hz_sys();
			}
		}

		static uint32_t get_hz_mco() { return get_hz_mco_pre() >> reg()->get_mco_shift(); }

		static uint32_t get_hz_rtc()
		{
			switch(reg()->get_src_rtc())
			{
				case reg_f0_rcc::SRC_RTC_HSE: return get_hz_hse() / 32;
				case reg_f0_rcc::SRC_RTC_LSE: return get_hz_lse();
				case reg_f0_rcc::SRC_RTC_LSI: return get_hz_lsi();
			}
		}

		static uint32_t get_hz_idwg() { return get_hz_lsi(); }

		static uint32_t get_hz_flitf() { return get_hz_hsi(); }
	};

} // namespace lac
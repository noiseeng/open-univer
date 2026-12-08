/* Copyright (C) Noise Engineering
 * SPDX-License-Identifier: MIT
 */

#pragma once
#include <atomic>
#include <cstdint>

#include <mcu/arm/reg_v6m_nvic.h>
#include <mcu/stm/stm32/reg_tim.h>

namespace lac
{
	template <typename mcu_t, uint32_t port, uint32_t TIM_HZ>
	struct per_f0_tim
	{
		const static uint32_t TIMER_HERTZ = TIM_HZ;
		const static uint32_t MS_SCALE	  = TIMER_HERTZ / 1000;
		const static uint32_t US_SCALE	  = TIMER_HERTZ / 1000000;
		const static uint32_t NS_SCALE	  = TIMER_HERTZ / 1000000000;
		const static uint32_t PORT		  = port;

		constexpr static uint32_t ms_to_clk(uint32_t ms) { return ms * MS_SCALE; }

		constexpr static uint32_t us_to_clk(uint32_t us) { return us * US_SCALE; }

		constexpr static uint32_t clk_to_us(uint32_t clk) { return clk / US_SCALE; }

		constexpr static uint32_t ns_to_clk(uint32_t ns) { return ns * NS_SCALE; }

		static reg_tim* reg() { return (reg_tim*)port; }

		static uint32_t read() { return reg()->read(); }

		static void delay_ck(uint32_t tics)
		{
			uint32_t start = read();
			while(read() - start < tics) {}
			std::atomic_signal_fence(std::memory_order_seq_cst);
		}

		static void delay_ms(uint32_t ms) { delay_ck(ms_to_clk(ms)); }

		static void delay_us(uint32_t us) { delay_ck(us_to_clk(us)); }

		static void delay_ns(uint32_t ns) { delay_ck(ns_to_clk(ns)); }

		static void freerun()
		{
			mcu_t::template enable_clock<port>();
			reg()->freerun();
		}

		static uint32_t get_clk() { return read(); }

		constexpr static uint32_t get_hz() { return TIMER_HERTZ; }

		static void enable_irq()
		{
			mcu_t::get_nvic()->enable_irq(get_irq());
			reg()->set_urs();
			reg()->enable_irq();
		}

		static void enable_delay_update() { reg()->enable_delay_update(); }

		static void set_fastest() { reg()->set_fastest(); }

		static void set_down() { reg()->set_down(); }

		static void set_next_delay(uint32_t delay) { reg()->set_next_delay(delay); }

		static void set_delay_hz(uint32_t hz) { set_next_delay(TIM_HZ / hz); }

		static void enable() { reg()->enable(); }

		constexpr static typename mcu_t::irq_t get_irq() { return mcu_t::get_tim_irq(port); }

		static void clear_irq() { reg()->clear_uif(); }

		template <class cb_t>
		static void delay_ms_poll(uint32_t ms, cb_t cb)
		{
			int32_t clk	 = ms_to_clk(ms);
			int32_t time = get_clk();

			while(((int32_t)get_clk() - time) < clk)
			{
				if(!cb())
				{
					return;
				}
			}
		}
	};

} // namespace lac
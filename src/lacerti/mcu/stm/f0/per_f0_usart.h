/* Copyright (C) Noise Engineering
 * SPDX-License-Identifier: MIT
 */

#pragma once
#include <cstdint>
#include <mcu/stm/f0/reg_f0_dma.h>
#include <mcu/stm/stm32/dma_xfer.h>
#include <utl/bug.h>

#include "per_f0_dma.h"
#include "reg_f0_usart.h"
#include <mcu/arm/reg_v6m_nvic.h>

namespace lac
{
	template <typename mcu_t, uint32_t base, typename tx_pin, typename rx_pin, typename timer_t>
	struct per_f0_usart
	{
		const static bool IS_TX = !tx_pin::is_null();
		static_assert(!IS_TX || tx_pin::is_alt(), "tx pin isnt alt");

		const static bool IS_RX = !rx_pin::is_null();
		static_assert(!IS_RX || rx_pin::is_alt(), "rx pin isnt alt");

		using dma_tx = per_f0_dma<mcu_t,
								  mcu_t::DMA1,
								  mcu_t::get_dma_req_tx(base),
								  F0_DMA_PRIORITY_MEDIUM,
								  uint8_t,
								  uint8_t,
								  reg_f0_dma_channel::DMA_M2P,
								  false>;

		using dma_rx = per_f0_dma<mcu_t,
								  mcu_t::DMA1,
								  mcu_t::get_dma_req_rx(base),
								  F0_DMA_PRIORITY_MEDIUM,
								  uint8_t,
								  uint8_t,
								  reg_f0_dma_channel::DMA_P2M,
								  false>;

		static_assert(dma_xfer<dma_tx> && dma_xfer<dma_rx>);

		static reg_f0_usart* reg() { return (reg_f0_usart*)base; }

		per_f0_usart() {}

		per_f0_usart(uint32_t baud,
					 bool	  swap	   = false,
					 bool	  msbfirst = true,
					 bool	  inv_tx   = false,
					 bool	  tx_irq   = false,
					 bool	  rx_irq   = false)
		{ init(baud, swap, msbfirst, inv_tx, tx_irq, rx_irq); }

		static void init(uint32_t baud	   = 9600,
						 bool	  swap	   = false,
						 bool	  msbfirst = true,
						 bool	  inv_tx   = false,
						 bool	  tx_irq   = false,
						 bool	  rx_irq   = false)
		{
			mcu_t::template enable_clock<base>();

			tx_pin::init_out();
			rx_pin::init_in();

			reg()->disable();

			reg()->BRR = mcu_t::template get_uart_hz<base>() / baud;
			reg()->set_word_length(8);
			reg()->set_no_parity();
			reg()->set_msb_first(msbfirst);
			reg()->set_stop_bits(reg_f0_usart::STOP_ONE);
			reg()->set_pin_swap(swap);
			reg()->set_tx_invert(inv_tx);
			reg()->set_odis(true);

			if constexpr(IS_TX)
			{
				reg()->enable_tx();
			}

			if constexpr(IS_RX)
			{
				reg()->enable_rx();
			}

			reg()->enable();

			timer_t::delay_ms(5);

			flush();

			set_irq(tx_irq, rx_irq);
		}

		static void		enable_dma() { reg()->enable_dma(); }
		static uint32_t get_baud() { return mcu_t::template get_uart_hz<base>() / reg()->BRR; }
		static void		blk_send(uint8_t value) { reg()->blk_send(value); }
		static uint8_t	blk_recv() { return reg()->blk_recv(); }
		static void		flush() { reg()->flush(); }

		static void set_irq_txe(bool f) { reg()->set_irq_txe(f); }

		template <class cbr_t, class cbd_t>
		static void read(cbr_t cbr, cbd_t cbd)
		{
			while(cbr() && reg()->is_rxne())
			{
				cbd(reg()->blk_recv());
			}
		}

		template <class cbr_t, class cbd_t>
		static void write(cbr_t rdy, cbd_t data)
		{
			while(reg()->is_txe() && rdy())
			{
				reg()->TDR = data();
			}
		}

		inline static uint32_t lost_data = false;

		template <class cbrx_t, class cbtxq_t, class cbtx_t>
		static void irq(cbrx_t cbrx, cbtxq_t cbtxq, cbtx_t cbtx)
		{
			while(reg()->is_rxne())
			{
				cbrx((uint8_t)reg()->RDR);
			}

			while(reg()->get_irq_txe() && reg()->is_txe())
			{
				if(cbtxq())
				{
					reg()->TDR = cbtx();
				}
				else
				{
					set_irq_txe(false);
				}
			}

			if(reg()->is_ore())
			{
				lost_data += 1;

				reg()->clr_ore();
			}

			while(reg()->is_rxne())
			{
				cbrx((uint8_t)reg()->RDR);
			}
		}

		static void set_irq(bool tx, bool rx)
		{
			if(rx || tx)
			{
				mcu_t::get_nvic()->enable_irq(mcu_t::get_usart_irq(base));
			}
			else
			{
				mcu_t::get_nvic()->disable_irq(mcu_t::get_usart_irq(base));
			}

			reg()->set_irq_rxne(rx);
			reg()->set_irq_txe(tx);
		}

		bool dma_recv_ready() const { return !reg()->is_rxne(); }

		uint32_t dma_recv_remain() const { return dma_rx::get_remain(); }

		void dma_recv(uint32_t count, uint8_t* data)
		{
			lac_assert(count > 0);
			lac_assert(dma_recv_ready());
			reg()->set_dma_rx(false);
			reg()->flush();
			dma_rx::start(&(reg()->RDR), (void*)data, count);
			reg()->set_dma_rx(true);
		}

		bool dma_send_ready() const { return reg()->is_txe(); }

		void dma_send(uint32_t count, const uint8_t* data)
		{
			lac_assert(count > 0);
			lac_assert(dma_send_ready());
			reg()->set_tccf();
			dma_tx::start(&(reg()->TDR), (void*)data, count);
			reg()->set_dma_tx(true);
		}

		void remap_dma()
		{
			// remap dma to channels 4,5 instead of 2,3 if it's being used for I2c
			auto* rcc	 = mcu_t::get_rcc();
			auto* syscfg = mcu_t::get_syscfg();
			rcc->enable_syscfg();
			syscfg->dma_remap_usart1();
		}
	};
} // namespace lac

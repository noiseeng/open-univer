/* Copyright (C) Noise Engineering
 * SPDX-License-Identifier: MIT
 */

#pragma once
#include <cstdint>

#include <bug/compiler.h>
#include <mcu/stm/stm32/reg_usart.h>

namespace lac
{
	struct reg_f0_usart : reg_usart
	{
		void wait_tc()
		{
			while(!ISR_TC::get(ISR))
				;
		}

		void wait_txe()
		{
			while(!ISR_TXE::get(ISR))
				;
		}

		void wait_busy()
		{
			while(ISR_BUSY::get(ISR))
				;
		}

		void wait_rxne()
		{
			while(!ISR_RXNE::get(ISR))
				;
		}

		void read(uint8_t& val) { val = (uint8_t)RDR; }
		void write(uint8_t val) { TDR = val; }

		bool tx_empty() { return ISR_TXE::get(ISR); }
		bool tx_cplt() { return ISR_TC::get(ISR); }
		bool rx_not_empty() { return ISR_RXNE::get(ISR); }

		bool is_ore() const { return ISR_ORE::get(ISR); }
		void clr_ore() { ICR_ORECF::set(ICR); }

		bool is_txe() const { return ISR_TXE::get(ISR); }
		void wait_txe() const
		{
			while(!is_txe())
				;
		}

		bool is_tc() const { return ISR_TC::get(ISR); }
		void wait_tc() const
		{
			while(!is_tc())
				;
		}

		bool is_rxne() const { return ISR_RXNE::get(ISR); }
		void wait_rxne() const
		{
			while(!is_rxne())
				;
		}

		void set_odis(bool s) { CR3_OVRDIS::set(CR3, s); }

		void enable_dma()
		{
			CR3_DMAT::set(CR3);
			CR3_DMAR::set(CR3);
		}

		void set_irq_txe(bool f) { CR1_TXEIE::set(CR1, f); }
		bool get_irq_txe() const { return CR1_TXEIE::get(CR1); }

		void set_irq_tc(bool f) { CR1_TCIE::set(CR1, f); }
		bool get_irq_tc() const { return CR1_TCIE::get(CR1); }

		void set_irq_rxne(bool f) { CR1_RXNEIE::set(CR1, f); }
		bool get_irq_rxne() const { return CR1_RXNEIE::get(CR1); }

		void send(uint8_t* str, uint32_t size)
		{
			wait_busy();
			uint32_t send_count = 0;

			while(send_count < size)
			{
				TDR = str[send_count++];
				wait_tc();
			}
			ICR_TCCF::set(ICR);
		}

		void send_receive(uint8_t* send_str, uint8_t* receive_str, uint32_t size)
		{
			wait_busy();
			uint32_t send_count = 0;
			uint32_t rcv_count	= 0;

			wait_txe();
			TDR = send_str[send_count++];

			while(send_count < size || rcv_count < size)
			{
				if((send_count < size))
				{
					wait_txe();
					TDR = send_str[send_count++];
				}
				if((rcv_count < size))
				{
					wait_rxne();
					receive_str[rcv_count++] = (uint8_t)(RDR);
				}
			}
			ICR_TCCF::set(ICR);
		}

		void blk_send(uint8_t value)
		{
			wait_txe();
			TDR = value;
			wait_tc();
		}

		uint8_t blk_recv()
		{
			wait_rxne();
			return (uint8_t)RDR;
		}

		void flush()
		{
			while(is_rxne())
			{
				volatile uint8_t r = (uint8_t)RDR;
				bug::ignore(r);
			}

			wait_tc();

			while(is_rxne())
			{
				volatile uint8_t r = (uint8_t)RDR;
				bug::ignore(r);
			}
		}
	};

} // namespace lac
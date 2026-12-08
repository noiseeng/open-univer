/* Copyright (C) Noise Engineering
 * SPDX-License-Identifier: MIT
 */

#pragma once
#include "reg_f0_usb_buffer.h"
#include <atomic>
#include <cstdint>
#include <utl/bug.h>

namespace lac
{
#pragma pack(push, 1)

	struct reg_f0_usb_pma
	{
		reg_f0_usb_buffer endpoints[8];

		const static uint32_t PMA_START = sizeof(endpoints);
		const static uint32_t PMA_END	= 1024;

		volatile uint8_t data[PMA_END - PMA_START];

		volatile uint8_t*		raw() { return (volatile uint8_t*)this; }
		const volatile uint8_t* raw() const { return (const volatile uint8_t*)this; }

		void setup(uint32_t ep, uint32_t addr_tx, uint32_t count_tx, uint32_t addr_rx, uint32_t count_rx)
		{
			lac_assert(ep < 8);
			lac_assert((addr_tx & 1) == 0);
			lac_assert((addr_rx & 1) == 0);
			lac_assert(count_tx < 1024);
			lac_assert(addr_tx != addr_rx);

			endpoints[ep].set_addr_tx((uint16_t)addr_tx);
			endpoints[ep].set_bytes_tx((uint16_t)count_tx);
			lac_assert(endpoints[ep].ADDR_TX == addr_tx);
			lac_assert(endpoints[ep].COUNT_TX == count_tx);

			endpoints[ep].set_addr_rx((uint16_t)addr_rx);
			endpoints[ep].set_bytes_rx(count_rx);
			lac_assert(endpoints[ep].ADDR_RX == addr_rx);
			lac_assert(endpoints[ep].get_bytes_rx() == count_rx);
		}

		const uint8_t* get_raw_rx(uint32_t ep) const { return (const uint8_t*)(raw() + endpoints[ep].ADDR_RX); }

		uint32_t get_count_rx(uint32_t ep) const { return endpoints[ep].get_count_rx(); }

		uint32_t get_count_tx(uint32_t ep) const { return endpoints[ep].get_count_tx(); }

		constexpr static uint16_t u8tou16(const uint8_t* u8) { return (u8[1] << 8) | u8[0]; }

		void set_tx(uint32_t ep, uint32_t amt, const uint8_t* datab)
		{
			volatile uint16_t* dst = (volatile uint16_t*)(raw() + endpoints[ep].ADDR_TX);

			for(uint32_t i = 0; i < amt / 2; i++)
			{
				//must write in 16 bit chunks so twiddle to avoid alignment issues
				dst[i] = u8tou16(datab + 2 * i);
			}

			if(amt & 1)
			{
				dst[amt / 2] = datab[amt - 1];
			}

			std::atomic_thread_fence(std::memory_order_seq_cst);

			endpoints[ep].set_bytes_tx(amt);
		}

		void clear()
		{
			volatile uint8_t* pma = raw();

			for(uint32_t i = 0; i < reg_f0_usb_pma::PMA_END; i++)
			{
				pma[i] = (uint8_t)0;
			}
		}
	};
#pragma pack(pop)

} // namespace lac
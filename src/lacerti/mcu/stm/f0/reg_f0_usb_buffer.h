/* Copyright (C) Noise Engineering
 * SPDX-License-Identifier: MIT
 */

#pragma once
#include <cstdint>
#include <utl/bug.h>

namespace lac
{
#pragma pack(push, 1)
	struct reg_f0_usb_buffer
	{
		const static uint16_t BL_SIZE = 0x8000;

		volatile uint16_t ADDR_TX;
		volatile uint16_t COUNT_TX;
		volatile uint16_t ADDR_RX;
		volatile uint16_t COUNT_RX;

		void set_addr_tx(uint32_t v)
		{
			volatile uint16_t* p = &ADDR_TX;
			*p					 = (uint16_t)v;
		}

		void set_bytes_tx(uint32_t v)
		{
			volatile uint16_t* p = &COUNT_TX;
			*p					 = (uint16_t)v;
		}

		void set_addr_rx(uint32_t v)
		{
			volatile uint16_t* p = &ADDR_RX;
			*p					 = (uint16_t)v;
		}

		uint32_t get_bytes_rx() const
		{
			uint32_t count = (COUNT_RX >> 10) & 31;

			if(COUNT_RX & BL_SIZE)
			{
				return (count + 1) * 32;
			}
			else
			{
				return count * 2;
			}
		}

		void set_bytes_rx(uint32_t bytes)
		{
			lac_assert((bytes & 1) == 0);

			uint32_t blsize	   = 0;
			uint32_t num_block = 0;
			uint32_t count	   = 0;

			if(bytes <= 62)
			{
				num_block = bytes / 2;
			}
			else
			{
				blsize	  = BL_SIZE;
				num_block = (bytes / 32) - 1;
			}

			COUNT_RX = (uint16_t)(blsize | (num_block << 10) | count);
		}

		uint32_t get_count_rx() const { return COUNT_RX & 1023; }

		uint32_t get_count_tx() const { return COUNT_TX; }
	};
#pragma pack(pop)

} // namespace lac
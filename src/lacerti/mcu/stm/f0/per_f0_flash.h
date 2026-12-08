/* Copyright (C) Noise Engineering
 * SPDX-License-Identifier: MIT
 */

#pragma once
#include <atomic>
#include <bug/compiler.h>
#include <cstdint>
#include <cstring>
#include <utl/bug.h>

#include "reg_f0_flash.h"

namespace lac
{
	template <typename mcu_t, uint32_t address>
	struct per_f0_flash
	{
		static reg_f0_flash* reg() { return (reg_f0_flash*)address; }

		static uint32_t get_page_size()
		{
			const auto& dbg = *mcu_t::get_dbgmcu();

			if(dbg.is_f04() || dbg.is_f03() || dbg.is_f05())
			{
				return 1024;
			}

			if(dbg.is_f07() || dbg.is_f09())
			{
				return 2048;
			}

			uint32_t i = dbg.IDCODE;
			bug::ignore(i);
			lac_assert(false);

			return 2048;
		}

		static void blk_erase_page(const uint8_t* page)
		{
			auto* fl = reg();
			fl->unlock();
			fl->erase((void*)page);
			fl->wait_busy();
			fl->check_eop();
			fl->lock();

			std::atomic_thread_fence(std::memory_order_seq_cst);

			lac_assert(!fl->has_error());

			volatile const uint32_t* p = (uint32_t*)page;
			bug::ignore(p);

			const uint32_t page_size = get_page_size();

			bool page_ok = true;

			for(uint32_t i = 0; i < page_size / sizeof(uint32_t); i++)
			{
				page_ok &= p[i] == 0xFFFFFFFF;
			}

			lac_assert(page_ok);
		}

		static void start_write()
		{
			auto* fl = reg();
			fl->unlock();
			bool s = fl->program();
			bug::ignore(s);
			lac_assert(s);
		}

		static void write(const uint16_t src, volatile uint16_t* dst)
		{
			auto* fl = reg();
			*dst	 = src;
			fl->wait_busy();
			bool s = !fl->has_error();
			lac_assert(*dst == src);
			bug::ignore(s);
			lac_assert(s);
		}

		static void stop_write()
		{
			auto* fl = reg();
			fl->wait_busy();
			fl->check_eop();
			fl->lock();
		}

		static void blk_write(uint32_t size, const uint8_t* src8, const uint8_t* dst8)
		{
			auto*					 fl	 = reg();
			volatile const uint16_t* src = (volatile const uint16_t*)src8;
			volatile uint16_t*		 dst = (volatile uint16_t*)dst8;

			bool s = true;

			fl->unlock();

			s &= fl->program();

			for(uint32_t i = 0; i < size / 2 && s; i++)
			{
				std::atomic_thread_fence(std::memory_order_seq_cst);
				dst[i] = src[i];
				lac_assert(dst[i] == src[i]);
				fl->wait_busy();
				s &= !fl->has_error();
				lac_assert(s);
			}

			fl->wait_busy();
			fl->check_eop();
			fl->lock();
		}

		template <typename value>
		static void blk_write(const value* src, value* flash)
		{ blk_write(sizeof(value), (const uint8_t*)src, (uint8_t*)flash); }

		static bool blk_erase_write_core(uint32_t count, const uint16_t* src, const uint16_t* dst)
		{
			auto* fl = reg();

			fl->unlock();

			if(!fl->erase((void*)dst))
			{
				return false;
			}

			fl->wait_busy();
			fl->check_eop();

			if(!fl->program())
			{
				return false;
			}

			fl->wait_busy();

			for(uint32_t i = 0; i < count; i++)
			{
				((uint16_t*)dst)[i] = src[i];

				fl->wait_busy();

				if(fl->has_error())
				{
					return false;
				}

				lac_assert(dst[i] == src[i]);
			}

			return true;
		}

		static bool blk_erase_write(uint32_t size, const uint8_t* src8, const uint8_t* dst8)
		{
			bool  s	 = true;
			auto* fl = reg();

			lac_assert(size % 2 == 0);

			if(memcmp(src8, dst8, size))
			{
				fl->unlock();
				s = blk_erase_write_core(size / sizeof(uint16_t), (uint16_t*)src8, (uint16_t*)dst8);
				fl->lock();

				lac_assert(s);

				lac_assert(!memcmp(src8, dst8, size));
			}

			return s;
		}
	};

} // namespace lac
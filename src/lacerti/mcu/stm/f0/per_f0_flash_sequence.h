/* Copyright (C) Noise Engineering
 * SPDX-License-Identifier: MIT
 */

#pragma once
#include <atomic>
#include <cstdint>
#include <utl/bug.h>
#include <utl/std.h>

namespace lac
{
	template <typename timer_t, typename per_t, typename save_t, uint32_t flash_size, uint32_t max_page_count = 32>
	struct per_f0_flash_sequence
	{
		static_assert(sizeof(save_t) % 4 == 0, "save must be multiple of 4");

		struct save_t_interface
		{
			void defaults() {}
			bool is_valid() const { return true; }
		};

		const static uint32_t FLASH_SIZE	 = flash_size;
		const static uint32_t HEADER_SIZE	 = sizeof(uint32_t);
		const static uint32_t EMPTYU32		 = 0xFFFFFFFF;
		const static uint32_t INVALID		 = 0xFFFFFFFF;
		const static uint32_t MAX_PAGE_COUNT = max_page_count;

		const uint8_t* flash = 0;

		uint32_t page_size	   = 0;
		uint32_t page_count	   = 0;
		uint32_t save_per_page = 0;
		uint32_t sequence	   = 1;
		uint32_t current_p	   = 0;
		uint32_t current_s	   = 0;

		uint32_t status[MAX_PAGE_COUNT]; //empty ? 0 : sequence

		uint32_t* get_page(int p) const { return (uint32_t*)(flash + p * page_size); }

		uint32_t get_page_status(int p) const
		{
			uint32_t s = get_page(p)[0];
			return s == EMPTYU32 ? 0 : s;
		}

		save_t* get_page_save(int p) const { return (save_t*)(get_page(p) + HEADER_SIZE / sizeof(uint32_t)); }

		save_t* get_save(uint32_t p, uint32_t s = 0) const { return get_page_save(p) + s; }

		save_t* get_current_save() const { return get_save(current_p, current_s); }

		void erase(uint32_t p)
		{
			uint32_t* page = get_page(p);

			for(uint32_t i = 0; i < page_size / sizeof(uint32_t); i++)
			{
				if(page[i] != EMPTYU32)
				{
					per_t::blk_erase_page((uint8_t*)page);
					return;
				}
			}
		}

		uint32_t is_page_used(uint32_t p) const
		{
			const uint32_t* fp = get_page(p);

			for(uint32_t i = 0; i < page_size / sizeof(uint32_t); i++)
			{
				if(fp[i] != EMPTYU32)
				{
					return fp[0];
				}
			}

			return 0;
		}

		bool is_page_valid(uint32_t p) const { return get_page(p)[0] != 0 && get_page_save(p)->is_valid(); }

		save_t* get_save_in_page(uint32_t p) const
		{
			save_t* saves = get_page_save(p);
			save_t* st	  = 0;

			for(uint32_t s = 0; s < save_per_page; s++)
			{
				if(saves[s].is_valid())
				{
					st = saves + s;
				}
			}

			return st;
		}

		void next_page()
		{
			sequence  = sequence + 1;
			current_p = (current_p + 1) % page_count;
			current_s = INVALID;

			if(status[current_p])
			{ //if we have wrapped around than we need to erase the next page
				erase(current_p);
			}

			per_t::template blk_write<uint32_t>(&sequence, get_page(current_p));

			status[current_p] = sequence;
		}

		save_t* next_save()
		{
			if(current_s != INVALID && current_s + 1 >= save_per_page)
			{
				next_page();
			}

			current_s += 1;

			return get_current_save();
		}

		save_t* init(const uint8_t* f, save_t& save_load)
		{
			page_size	  = per_t::get_page_size();
			page_count	  = FLASH_SIZE / page_size;
			save_per_page = (page_size - HEADER_SIZE) / sizeof(save_t);

			lac_assert(sizeof(save_t) < page_size - HEADER_SIZE);
			lac_assert(FLASH_SIZE % page_size == 0);
			lac_assert(page_count <= MAX_PAGE_COUNT);

			asm("" : "+r"(f));
			flash = f;

			uint32_t max_seq   = 0;
			uint32_t max_seq_p = 0;

			for(uint32_t p = 0; p < page_count; p++)
			{
				bool valid = is_page_valid(p);
				bool used  = is_page_used(p);

				if(!valid)
				{
					erase(p);
				}
				else if(!used)
				{
					status[p] = 0;
				}
				else //used && valid
				{
					status[p] = get_page_status(p);

					if(status[p] > max_seq)
					{
						max_seq	  = status[p];
						max_seq_p = p;
					}
				}
			}

			if(max_seq)
			{
				sequence  = max_seq;
				current_p = max_seq_p;
			}

			save_t* fs = get_save_in_page(current_p);

			if(fs)
			{
				current_s = fs - get_page_save(current_p);
				memcpy(&save_load, fs, sizeof(save_t));
			}
			else
			{
				save_load.defaults();
			}

			for(uint32_t p = 0; p < page_count; p++)
			{
				if(status[p] != 0)
				{
					if(fs && p == current_p)
					{
						continue;
					}
					erase(p);
					status[p] = 0;
					lac_assert(!is_page_used(p));
				}
			}

			if(!fs)
			{
				next_page();
				save(&save_load);
			}

			return get_current_save();
		}

		bool changed(const save_t* v) const { return changed(v, get_current_save()); }

		bool changed(const save_t* v, const save_t* y) const { return !lac::same(*v, *y); }

		const save_t* save(const save_t* v)
		{
			if(current_s != INVALID && !changed(v))
			{
				return 0;
			}

			save_t* slot = next_save();

			lac_assert(v->is_valid());

			per_t::template blk_write<save_t>(v, slot);

			std::atomic_thread_fence(std::memory_order_seq_cst);

			lac_assert(slot->is_valid());

			return get_current_save();
		}

		uint32_t last_change_time = 0;

		bool pol_save(const save_t* v, save_t* tmp, uint32_t timeout)
		{
			if(!changed(v))
			{
				return false;
			}
			else if(changed(v, tmp))
			{
				last_change_time = timer_t::get_clk();
				*tmp			 = *v;
				return false;
			}
			else
			{
				if(timer_t::get_clk() - last_change_time > timeout)
				{
					save(tmp);
					return true;
				}
				return false;
			}
		}
	};
} // namespace lac
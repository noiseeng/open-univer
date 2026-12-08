/* Copyright (C) Noise Engineering
 * SPDX-License-Identifier: MIT
 */

#pragma once
#include <bug/compiler.h>
#include <cstdint>
#include <utl/bitfield.h>
#include <utl/bitflag.h>
#include <utl/bug.h>

namespace lac
{
	struct reg_f0_flash
	{
		volatile uint32_t ACR;
		volatile uint32_t KEYR;
		volatile uint32_t OPTKEYR;
		volatile uint32_t SR;
		volatile uint32_t CR;
		volatile uint32_t AR;
		volatile uint32_t RESERVED;
		volatile uint32_t OBR;
		volatile uint32_t WRPR;

		using ACR_PRFTBS  = bitflag<5>;
		using ACR_PRFTBE  = bitflag<4>;
		using ACR_LATENCY = bitfield<0, 3>;

		using SR_EOP	  = bitflag<5>;
		using SR_WRPRTERR = bitflag<4>;
		using SR_PGERR	  = bitflag<2>;
		using SR_BSY	  = bitflag<0>;

		using CR_OBL_LAUNCH = bitflag<13>;
		using CR_EOPIE		= bitflag<12>;
		using CR_ERRIE		= bitflag<10>;
		using CR_OPTWRE		= bitflag<9>;
		using CR_LOCK		= bitflag<7>;
		using CR_STRT		= bitflag<6>;
		using CR_OPTER		= bitflag<5>;
		using CR_OPTPG		= bitflag<4>;
		using CR_MER		= bitflag<2>;
		using CR_PER		= bitflag<1>;
		using CR_PG			= bitflag<0>;

		using OBR_DATA1			   = bitfield<24, 8>;
		using OBR_DATA0			   = bitfield<16, 8>;
		using OBR_BOOT_SEL		   = bitflag<15>;
		using OBR_RAM_PARITY_CHECK = bitflag<14>;
		using OBR_VDDA_MONITOR	   = bitflag<13>;
		using OBR_NBOOT1		   = bitflag<12>;
		using OBR_NBOOT0		   = bitflag<11>;
		using OBR_NRST_STDBY	   = bitflag<10>;
		using OBR_NRST_STOP		   = bitflag<9>;
		using OBR_WDG_SW		   = bitflag<8>;
		using OBR_RDPRT			   = bitfield<1, 2>;
		using OBR_OPTERR		   = bitflag<0>;

		void init()
		{
			ACR_PRFTBE::set(ACR);
			ACR_PRFTBS::set(ACR);
			ACR_LATENCY::set(ACR, 1);
		}

		const static uint32_t PAGE_ALIGN = 2048;

		const static uint32_t KEY1 = 0x45670123;
		const static uint32_t KEY2 = 0xCDEF89AB;

		bool is_busy() { return SR_BSY::get(SR) != 0; }

		bug_no_inline void wait_busy()
		{
			while(is_busy())
				;
		}

		bug_no_inline void assert_unlocked() { lac_assert(CR_LOCK::get(CR) == 0); }

		void check_eop()
		{
			wait_busy();

			assert_unlocked();

			lac_assert(SR & SR_EOP::BIT);

			SR_EOP::set(SR);
		}

		bug_no_inline void unlock()
		{
			wait_busy();

			if(CR_LOCK::get(CR) != 0)
			{
				KEYR = KEY1;
				KEYR = KEY2;
			}

			assert_unlocked();
		}

		bool has_wp_error() const { return SR_WRPRTERR::get(SR); }

		bool has_pg_error() const { return SR_PGERR::get(SR); }

		bool has_error() const { return has_pg_error() || has_wp_error(); }

		bool lock()
		{
			CR_PER::clr(CR);
			CR_MER::clr(CR);
			CR_PG::clr(CR);
			CR_LOCK::set(CR);

			return !has_error();
		}

		bool erase(void* page)
		{
			wait_busy();
			SR_EOP::set(SR);
			CR_PER::set(CR);
			CR_MER::clr(CR);
			CR_PG::clr(CR);
			AR = (uint32_t)page;
			CR_STRT::set(CR);
			return !has_error();
		}

		bool program()
		{
			wait_busy();
			CR_PER::clr(CR);
			CR_MER::clr(CR);
			CR_PG::set(CR);
			return !has_error();
		}
	};

} // namespace lac
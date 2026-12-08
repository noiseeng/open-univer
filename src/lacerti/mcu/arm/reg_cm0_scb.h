/* Copyright (C) Noise Engineering
 * SPDX-License-Identifier: MIT
 */

#pragma once
#include <mcu/arm/mcu_arm_v6m.h>
#include <utl/bitfield.h>
#include <utl/bitflag.h>

#include <atomic>
#include <cstdint>

namespace lac
{
	struct reg_cm0_scb
	{
		// skips auxiliary control register
		const volatile uint32_t CPUID;
		volatile uint32_t		ICSR;
		const volatile uint32_t VTOR; // doesn't work on f0
		volatile uint32_t		AIRCR;
		volatile uint32_t		SCR;
		volatile uint32_t		CCR;
		volatile uint32_t		SHPR2;
		volatile uint32_t		SHPR3;
		volatile uint32_t		SHCSR;
		volatile uint32_t		DFSR;

		using CPUID_IMPLEMENTER	 = bitfield<24, 8>;
		using CPUID_VARIANT		 = bitfield<20, 4>;
		using CPUID_ARCHITECTURE = bitfield<20, 4>;
		using CPUID_PARTNO		 = bitfield<4, 12>;
		using CPUID_REVISION	 = bitfield<0, 4>;

		using ICSR_NMIPENDSET  = bitflag<31>;
		using ICSR_PENDSVSET   = bitflag<28>;
		using ICSR_PENDSVCLR   = bitflag<27>;
		using ICSR_PENDSTSET   = bitflag<26>;
		using ICSR_PENDSTCLR   = bitflag<25>;
		using ICSR_ISRPREEMPT  = bitflag<23>;
		using ICSR_ISRPENDING  = bitflag<22>;
		using ICSR_VECTPENDING = bitfield<12, 9>;
		using ICSR_VECTACTIVE  = bitfield<0, 9>;

		using AIRCR_VECTKEY		  = bitfield<16, 16>; //in the documentation, VECTKEY is Write-only and VECTKEYSTAT is Read-only
		using AIRCR_ENDIANNESS	  = bitflag<15>;
		using AIRCR_SYSRESETREQ	  = bitflag<2>;
		using AIRCR_VECTCLRACTIVE = bitflag<1>;

		using SCR_SEVONPEND	  = bitflag<4>;
		using SCR_SLEEPDEEP	  = bitflag<2>;
		using SCR_SLEEPONEXIT = bitflag<1>;

		using CCR_STKALIGN	  = bitflag<9>;
		using CCR_UNALIGN_TRP = bitflag<3>;

		using SHPR2_PRI_11 = bitfield<30, 2>;

		using SHPR2_PRI_15 = bitfield<30, 2>;
		using SHPR2_PRI_14 = bitfield<22, 2>;

		using SHCSR_SVCALLPENDED = bitflag<15>;

		using DFSR_EXTERNAL = bitflag<4>;
		using DFSR_VCATCH	= bitflag<3>;
		using DFSR_DWTTRAP	= bitflag<2>;
		using DFSR_BKPT		= bitflag<1>;
		using DFSR_HALTED	= bitflag<0>;

		void reset()
		{
			mcu_arm_v6m::dsb();

			AIRCR = AIRCR_VECTKEY::val(0x5FA) | AIRCR_SYSRESETREQ::BIT;

			mcu_arm_v6m::dsb();

			for(;;) {}
		}
	};

} // namespace lac
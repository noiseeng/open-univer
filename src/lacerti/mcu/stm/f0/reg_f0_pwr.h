/* Copyright (C) Noise Engineering
 * SPDX-License-Identifier: MIT
 */

#pragma once
#include <utl/bitfield.h>
#include <utl/bitflag.h>

#include <cstdint>

namespace lac
{
	struct reg_f0_pwr
	{
		volatile uint32_t CR;
		volatile uint32_t CSR;

		using CR1_LPDS = bitflag<0>;
		using CR1_PDDS = bitflag<1>;
		using CR1_CWUF = bitflag<2>;
		using CR1_CSBF = bitflag<3>;
		using CR1_PVDE = bitflag<4>;
		using CR1_PLS  = bitfield<5, 2>;
		using CR1_DBP  = bitflag<8>;

		using CSR_WUF		 = bitflag<0>;
		using CSR_SBF		 = bitflag<1>;
		using CSR_PVDO		 = bitflag<2>;
		using CSR_VREFINTRDY = bitflag<3>;
		using CSR_EWUP		 = bitfield<8, 8>;
	};
} // namespace lac
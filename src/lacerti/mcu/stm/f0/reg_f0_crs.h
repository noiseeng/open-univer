/* Copyright (C) Noise Engineering
 * SPDX-License-Identifier: MIT
 */

#pragma once
#include <cstdint>
#include <utl/bitfield.h>
#include <utl/bitflag.h>

namespace lac
{
	struct reg_f0_crs
	{
		volatile uint32_t CR;
		volatile uint32_t CFGR;
		volatile uint32_t ISR;
		volatile uint32_t ICR;

		using CR_SYNCOKIE	= bitflag<0>;
		using CR_SYNCWARNIE = bitflag<1>;
		using CR_ERRIE		= bitflag<2>;
		using CR_ESYNCIE	= bitflag<3>;
		using CR_CEN		= bitflag<5>;
		using CR_AUTOTRIMEN = bitflag<6>;
		using CR_SWSYNC		= bitflag<7>;
		using CR_TRIM		= bitfield<8, 6>;

		using CFGR_RELOAD  = bitfield<0, 16>;
		using CFGR_FELIM   = bitfield<16, 8>;
		using CFGR_SYNCDIV = bitfield<24, 3>;
		using CFGR_SYNCSRC = bitfield<28, 2>;
		using CFGR_SYNCPOL = bitflag<31>;

		using ISR_SYNCOKF	= bitflag<0>;
		using ISR_SYNCWARNF = bitflag<1>;
		using ISR_ERRF		= bitflag<2>;
		using ISR_ESYNCF	= bitflag<3>;
		using ISR_SYNCERR	= bitflag<8>;
		using ISR_SYNCMISS	= bitflag<9>;
		using ISR_TRIMOVF	= bitflag<10>;
		using ISR_FEDIR		= bitflag<15>;
		using ISR_FECAP		= bitfield<16, 16>;

		using ICR_SYNCOKC	= bitflag<0>;
		using ICR_SYNCWARNC = bitflag<1>;
		using ICR_ERRC		= bitflag<2>;
		using ICR_ESYNCC	= bitflag<3>;

		enum crs_source
		{
			SRC_GPIO,
			SRC_LSE,
			SRC_USBSOF
		};

		void set_src(crs_source src) { CFGR_SYNCSRC::set(CFGR, src); }
		void set_polarity(bool rising) { CFGR_SYNCPOL::set(CFGR, !rising); }
		void set_clk_shift(uint32_t d) { CFGR_SYNCDIV::set(CFGR, d); }
		void set_reload_value(uint32_t r) { CFGR_RELOAD::set(CFGR, r); }
		void set_calibration(uint32_t c) { CR_TRIM::set(CR, c); }
		void set_error_limit(uint32_t l) { CFGR_FELIM::set(CFGR, l); }
		void enable() { CR_CEN::set(CR); }

		void init_usbsof()
		{
			set_src(reg_f0_crs::SRC_USBSOF);
			set_polarity(true);
			set_clk_shift(0);
			set_reload_value(48000000 / 1000 - 1);
			set_calibration(32);
			set_error_limit(34);
			enable();
		}
	};

} // namespace lac
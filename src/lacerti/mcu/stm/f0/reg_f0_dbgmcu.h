/* Copyright (C) Noise Engineering
 * SPDX-License-Identifier: MIT
 */

#pragma once
#include <cstdint>
#include <utl/bitfield.h>
#include <utl/bitflag.h>

namespace lac
{
	struct reg_f0_dbgmcu
	{
		volatile uint32_t IDCODE;
		volatile uint32_t CR;
		volatile uint32_t APB1FZ;
		volatile uint32_t APB2FZ;

		using IDCODE_REV_ID = bitfield<16, 16>;
		using IDCODE_DEV_ID = bitfield<0, 11>;

		using CR_DBG_STOP	 = bitflag<1>;
		using CR_DBG_STANDBY = bitflag<2>;

		using APB1FZ_DBG_TIM2_STOP			= bitflag<0>;
		using APB1FZ_DBG_TIM3_STOP			= bitflag<1>;
		using APB1FZ_DBG_TIM6_STOP			= bitflag<4>;
		using APB1FZ_DBG_TIM7_STOP			= bitflag<5>;
		using APB1FZ_DBG_TIM14_STOP			= bitflag<8>;
		using APB1FZ_DBG_RTC_STOP			= bitflag<10>;
		using APB1FZ_DBG_WWDG_STOP			= bitflag<11>;
		using APB1FZ_DBG_IWDG_STOP			= bitflag<12>;
		using APB1FZ_DBG_I2C1_SMBUS_TIMEOUT = bitflag<21>;
		using APB1FZ_DBG_CAN_STOP			= bitflag<25>;

		using APB2FZ_DBG_TIM1_STOP	= bitflag<11>;
		using APB2FZ_DBG_TIM15_STOP = bitflag<16>;
		using APB2FZ_DBG_TIM16_STOP = bitflag<17>;
		using APB2FZ_DBG_TIM17_STOP = bitflag<18>;

		uint32_t get_devid() const { return IDCODE_DEV_ID::get(IDCODE); }

		bool is_f03() const { return get_devid() == 0x444; }
		bool is_f04() const { return get_devid() == 0x445; }
		bool is_f05() const { return get_devid() == 0x440; }
		bool is_f07() const { return get_devid() == 0x448; }
		bool is_f09() const { return get_devid() == 0x442; }
	};

} // namespace lac
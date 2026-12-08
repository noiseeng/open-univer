/* Copyright (C) Noise Engineering
 * SPDX-License-Identifier: MIT
 */

#pragma once
#include <cstdint>

namespace lac
{
	struct reg_v6m_coredebug;
	struct reg_v6m_nvic;
	struct reg_cm0_scb;

	struct adr_v6m
	{
		const static uint32_t SCS		= 0xE000E000;
		const static uint32_t SYSTICK	= SCS + 0x0010;
		const static uint32_t NVIC		= SCS + 0x0100;
		const static uint32_t SCB		= SCS + 0x0D00;
		const static uint32_t CoreDebug = SCS + 0x0DF0;

		static auto* get_coredebug() { return (reg_v6m_coredebug*)CoreDebug; }
		static auto* get_nvic() { return (reg_v6m_nvic*)NVIC; }
		static auto* get_scb() { return (reg_cm0_scb*)SCB; }
	};
} // namespace lac

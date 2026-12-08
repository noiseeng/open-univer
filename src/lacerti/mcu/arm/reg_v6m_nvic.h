/* Copyright (C) Noise Engineering
 * SPDX-License-Identifier: MIT
 */

#pragma once
#include <cstdint>

namespace lac
{
	struct reg_v6m_nvic
	{
		volatile uint32_t		ISER;
		const volatile uint32_t RESERVED0[31];
		volatile uint32_t		ICER;
		const volatile uint32_t RESERVED1[31];
		volatile uint32_t		ISPR;
		const volatile uint32_t RESERVED2[31];
		volatile uint32_t		ICPR;
		const volatile uint32_t RESERVED3[31];
		const volatile uint32_t RESERVED4[64];
		volatile uint32_t		IP[8];

		template <typename irq_t>
		void enable_irq(irq_t irq)
		{ ISER = 1U << (uint32_t)irq; }

		template <typename irq_t>
		void disable_irq(irq_t irq)
		{ ICER = 1U << (uint32_t)irq; }
	};
} // namespace lac

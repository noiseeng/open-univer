/* Copyright (C) Noise Engineering
 * SPDX-License-Identifier: MIT
 */

#pragma once
#include <cstdint>
#include <utl/bug.h>

#include "reg_f0_dma.h"
#include <mcu/arm/reg_v6m_nvic.h>

namespace lac
{
	enum f0_dma_channel
	{
		F0_DMA_CHAN_INVALID = 0,
		F0_DMA_CHAN_1		= 1,
		F0_DMA_CHAN_2,
		F0_DMA_CHAN_3,
		F0_DMA_CHAN_4,
		F0_DMA_CHAN_5,
		F0_DMA_CHAN_6,
		F0_DMA_CHAN_7,
	};

	enum f0_dma_priority
	{
		F0_DMA_PRIORITY_LOW,
		F0_DMA_PRIORITY_MEDIUM,
		F0_DMA_PRIORITY_HIGH,
		F0_DMA_PRIORITY_VERY_HIGH,
	};

	template <typename mcu_t,
			  uint32_t		  base,
			  f0_dma_channel  channel,
			  f0_dma_priority priority,
			  typename ptype,
			  typename mtype,
			  uint32_t dir,
			  bool	   circ = true>
	struct per_f0_dma
	{
		static_assert(channel < 8);
		static_assert(channel > 0);

		static reg_f0_dma_channel* get_channel() { return reg()->channels + channel - 1; }
		static reg_f0_dma*		   reg() { return (reg_f0_dma*)base; }

		static void init(bool) {}

		static void start(volatile void* paddr, void* maddr, uint32_t words)
		{
			mcu_t::template enable_clock<base>();

			switch(dir)
			{
				case reg_f0_dma_channel::DMA_P2M: {
					get_channel()->init_p2m<priority, ptype, mtype, circ>();
					break;
				}
				case reg_f0_dma_channel::DMA_M2P: {
					get_channel()->init_m2p<priority, ptype, mtype>();
					break;
				}
				case reg_f0_dma_channel::DMA_M2M: break;
				default: lac_assert(false); break;
			}
			reg()->set_xfer(channel, paddr, maddr, words);
		}

		static void clr_irq_flags() { reg()->set_ifcr_ctcif(channel); }

		static bool tx_cplt() { return reg()->get_isr_ctcif(channel); }

		static uint32_t get_remain() { return get_channel()->get_remain(); }
	};
} // namespace lac
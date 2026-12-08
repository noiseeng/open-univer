/* Copyright (C) Noise Engineering
 * SPDX-License-Identifier: MIT
 */

#pragma once
#include <bug/eabi.h>
#include <cstdint>

#include <utl/bitfield.h>
#include <utl/bitflag.h>
#include <utl/bits.h>
#include <utl/bug.h>

namespace lac
{
	struct reg_f0_dma_channel
	{
		volatile uint32_t CCR;
		volatile uint32_t CNDTR;
		volatile uint32_t CPAR;
		volatile uint32_t CMAR;
		volatile uint32_t PAD;

		using CCR_MEM2MEM = bitflag<14>;
		using CCR_PL	  = bitfield<12, 2>;
		using CCR_MSIZE	  = bitfield<10, 2>;
		using CCR_PSIZE	  = bitfield<8, 2>;
		using CCR_MINC	  = bitflag<7>;
		using CCR_PINC	  = bitflag<6>;
		using CCR_CIRC	  = bitflag<5>;
		using CCR_DIR	  = bitflag<4>;
		using CCR_TEIE	  = bitflag<3>;
		using CCR_HTIE	  = bitflag<2>;
		using CCR_TCIE	  = bitflag<1>;
		using CCR_EN	  = bitflag<0>;

		using CNDTR_NDT = bitfield<0, 16>;

		enum DIR
		{
			DMA_P2M,
			DMA_M2P,
			DMA_M2M,
			DMA_DIR_COUNT
		};

		void stall()
		{
			while(CCR & CCR_EN::BIT)
				;
		}

		constexpr static uint32_t get_ccr_size(uint32_t bytes, uint32_t shift)
		{
			uint32_t field = 0;

			switch(bytes)
			{
				case 1: field = 0 << shift; break;
				case 2: field = 1 << shift; break;
				case 4: field = 2 << shift; break;
				default: bug::abort();
			}

			return field;
		}

		constexpr static uint32_t get_ccr_psize(uint32_t bytes) { return get_ccr_size(bytes, 8); }

		constexpr static uint32_t get_ccr_msize(uint32_t bytes) { return get_ccr_size(bytes, 10); }

		constexpr static uint32_t get_priority(uint32_t p) { return (p & 3) << 12; }

		uint16_t get_remain() { return (uint16_t)CNDTR_NDT::get(CNDTR); }

		void disable() { bits::reg_clr(CCR, CCR_EN::BIT); }

		void enable() { bits::reg_set(CCR, CCR_EN::BIT); }

		template <uint32_t priority, typename mtype, typename ptype, bool circ>
		void init_p2m()
		{
			CCR = get_ccr_msize(sizeof(mtype)) | get_ccr_psize(sizeof(ptype)) | get_priority(priority & 3);
			CCR_MINC::set(CCR);
			CCR_CIRC::set(CCR, circ);
			CCR_TCIE::set(CCR);
		}

		template <uint32_t priority, typename mtype, typename ptype>
		void init_m2p()
		{
			CCR = get_ccr_msize(sizeof(mtype)) | get_ccr_psize(sizeof(ptype)) | get_priority(priority & 3);
			CCR_MINC::set(CCR);
			CCR_DIR::set(CCR);
			CCR_TCIE::set(CCR);
		}

		bool is_m2p() { return CCR & CCR_DIR::BIT; }
	};

	static_assert(sizeof(reg_f0_dma_channel) == 20);

	struct reg_f0_dma
	{
		const static uint32_t CHANNEL_COUNT = 7;

		volatile uint32_t ISR;
		volatile uint32_t IFCR;

		reg_f0_dma_channel channels[CHANNEL_COUNT];

		using ISR_TEIF7 = bitflag<27>;
		using ISR_HTIF7 = bitflag<26>;
		using ISR_TCIF7 = bitflag<25>;
		using ISR_GIF7	= bitflag<24>;
		using ISR_TEIF6 = bitflag<23>;
		using ISR_HTIF6 = bitflag<22>;
		using ISR_TCIF6 = bitflag<21>;
		using ISR_GIF6	= bitflag<20>;
		using ISR_TEIF5 = bitflag<19>;
		using ISR_HTIF5 = bitflag<18>;
		using ISR_TCIF5 = bitflag<17>;
		using ISR_GIF5	= bitflag<16>;
		using ISR_TEIF4 = bitflag<15>;
		using ISR_HTIF4 = bitflag<14>;
		using ISR_TCIF4 = bitflag<13>;
		using ISR_GIF4	= bitflag<12>;
		using ISR_TEIF3 = bitflag<11>;
		using ISR_HTIF3 = bitflag<10>;
		using ISR_TCIF3 = bitflag<9>;
		using ISR_GIF3	= bitflag<8>;
		using ISR_TEIF2 = bitflag<7>;
		using ISR_HTIF2 = bitflag<6>;
		using ISR_TCIF2 = bitflag<5>;
		using ISR_GIF2	= bitflag<4>;
		using ISR_TEIF1 = bitflag<3>;
		using ISR_HTIF1 = bitflag<2>;
		using ISR_TCIF1 = bitflag<1>;
		using ISR_GIF1	= bitflag<0>;

		void set_isr_gif(int idx)
		{
			lac_assert(idx <= 7);
			bits::reg_set(ISR, 1 << (4 * idx));
		}

		void set_isr_tcif(int idx)
		{
			lac_assert(idx <= 7);
			bits::reg_set(ISR, 1 << (4 * idx + 1));
		}

		void set_isr_htif(int idx)
		{
			lac_assert(idx <= 7);
			bits::reg_set(ISR, 1 << (4 * idx + 2));
		}

		void set_isr_teif(int idx)
		{
			lac_assert(idx <= 7);
			bits::reg_set(ISR, 1 << (4 * idx + 3));
		}

		using IFCR_CTEIF7 = bitflag<27>;
		using IFCR_CHTIF7 = bitflag<26>;
		using IFCR_CTCIF7 = bitflag<25>;
		using IFCR_CGIF7  = bitflag<24>;
		using IFCR_CTEIF6 = bitflag<23>;
		using IFCR_CHTIF6 = bitflag<22>;
		using IFCR_CTCIF6 = bitflag<21>;
		using IFCR_CGIF6  = bitflag<20>;
		using IFCR_CTEIF5 = bitflag<19>;
		using IFCR_CHTIF5 = bitflag<18>;
		using IFCR_CTCIF5 = bitflag<17>;
		using IFCR_CGIF5  = bitflag<16>;
		using IFCR_CTEIF4 = bitflag<15>;
		using IFCR_CHTIF4 = bitflag<14>;
		using IFCR_CTCIF4 = bitflag<13>;
		using IFCR_CGIF4  = bitflag<12>;
		using IFCR_CTEIF3 = bitflag<11>;
		using IFCR_CHTIF3 = bitflag<10>;
		using IFCR_CTCIF3 = bitflag<9>;
		using IFCR_CGIF3  = bitflag<8>;
		using IFCR_CTEIF2 = bitflag<7>;
		using IFCR_CHTIF2 = bitflag<6>;
		using IFCR_CTCIF2 = bitflag<5>;
		using IFCR_CGIF2  = bitflag<4>;
		using IFCR_CTEIF1 = bitflag<3>;
		using IFCR_CHTIF1 = bitflag<2>;
		using IFCR_CTCIF1 = bitflag<1>;
		using IFCR_CGIF1  = bitflag<0>;

		void set_ifcr_cgif(uint32_t channel)
		{
			uint32_t idx = channel - 1;
			lac_assert(channel && (channel <= CHANNEL_COUNT));
			bits::reg_set(IFCR, 1 << (4 * idx));
		}

		bool get_isr_cgif(uint32_t channel)
		{
			uint32_t idx = channel - 1;
			lac_assert(channel && (channel <= CHANNEL_COUNT));
			return bits::reg_get(ISR, 1 << (4 * idx));
		}

		void set_ifcr_ctcif(uint32_t channel)
		{
			uint32_t idx = channel - 1;
			lac_assert(channel && (channel <= CHANNEL_COUNT));
			bits::reg_set(IFCR, 1 << (4 * idx + 1));
		}

		bool get_isr_ctcif(uint32_t channel)
		{
			uint32_t idx = channel - 1;
			lac_assert(channel && (channel <= CHANNEL_COUNT));
			return bits::reg_get(ISR, 1 << (4 * idx + 1));
		}

		void set_ifcr_chtif(uint32_t channel)
		{
			uint32_t idx = channel - 1;
			lac_assert(channel && (channel <= CHANNEL_COUNT));
			bits::reg_set(IFCR, 1 << (4 * idx + 2));
		}

		void set_ifcr_cteif(uint32_t channel)
		{
			uint32_t idx = channel - 1;
			lac_assert(channel && (channel <= CHANNEL_COUNT));
			bits::reg_set(IFCR, 1 << (4 * idx + 3));
		}

		constexpr reg_f0_dma_channel *get_channel(uint32_t idx) // base 1
		{
			lac_assert(idx && (idx <= CHANNEL_COUNT));
			return channels + idx - 1;
		}

		void set_xfer(uint32_t channel, volatile void *paddr, void *maddr, uint32_t words)
		{
			auto *ch = get_channel(channel);

			ch->disable();

			IFCR = (1 << (channel - 1));

			ch->CNDTR = words;
			ch->CPAR  = (uint32_t)paddr;
			ch->CMAR  = (uint32_t)maddr;

			ch->enable();
		}
	};

} // namespace lac
/* Copyright (C) Noise Engineering
 * SPDX-License-Identifier: MIT
 */

#pragma once
#include <cstddef>
#include <cstdint>
#include <utl/bitfield.h>
#include <utl/bitflag.h>

namespace lac
{
	struct reg_usart
	{
		volatile uint32_t CR1;
		volatile uint32_t CR2;
		volatile uint32_t CR3;
		volatile uint32_t BRR;
		volatile uint32_t GTPR;
		volatile uint32_t RTOR;
		volatile uint32_t RQR;
		volatile uint32_t ISR;
		volatile uint32_t ICR;
		volatile uint32_t RDR;
		volatile uint32_t TDR;
		volatile uint32_t PRESC;

		using CR1_UE	 = bitflag<0>;
		using CR1_UESM	 = bitflag<1>;
		using CR1_RE	 = bitflag<2>;
		using CR1_TE	 = bitflag<3>;
		using CR1_IDLEIE = bitflag<4>;
		using CR1_RXNEIE = bitflag<5>;
		using CR1_TCIE	 = bitflag<6>;
		using CR1_TXEIE	 = bitflag<7>;
		using CR1_PEIE	 = bitflag<8>;
		using CR1_PS	 = bitflag<9>;
		using CR1_PCE	 = bitflag<10>;
		using CR1_WAKE	 = bitflag<11>;
		using CR1_M0	 = bitflag<12>;
		using CR1_MME	 = bitflag<13>;
		using CR1_CMIE	 = bitflag<14>;
		using CR1_OVER8	 = bitflag<15>;
		using CR1_DEDT	 = bitfield<16, 5>;
		using CR1_DEAT	 = bitfield<21, 5>;
		using CR1_RTOIE	 = bitflag<26>;
		using CR1_EOBIE	 = bitflag<27>;
		using CR1_M1	 = bitflag<28>;
		using CR1_FIFOEN = bitflag<29>;
		using CR1_TXFEIE = bitflag<30>;
		using CR1_RXFFIE = bitflag<31>;

		using CR2_SLVEN	   = bitflag<0>;
		using CR2_DIS_NSS  = bitflag<3>;
		using CR2_ADDM7	   = bitflag<4>;
		using CR2_LBDL	   = bitflag<5>;
		using CR2_LBDIE	   = bitflag<6>;
		using CR2_LBCL	   = bitflag<8>;
		using CR2_CPHA	   = bitflag<9>;
		using CR2_CPOL	   = bitflag<10>;
		using CR2_CLKEN	   = bitflag<11>;
		using CR2_STOP	   = bitfield<12, 2>;
		using CR2_LINEN	   = bitflag<14>;
		using CR2_SWAP	   = bitflag<15>;
		using CR2_RXINV	   = bitflag<16>;
		using CR2_TXINV	   = bitflag<17>;
		using CR2_DATAINV  = bitflag<18>;
		using CR2_MSBFIRST = bitflag<19>;
		using CR2_ABREN	   = bitflag<20>;
		using CR2_ABRMOD   = bitfield<21, 2>;
		using CR2_RTOEN	   = bitflag<23>;
		using CR2_ADD	   = bitfield<24, 8>;

		using CR3_EIE	  = bitflag<0>;
		using CR3_IREN	  = bitflag<1>;
		using CR3_IRLP	  = bitflag<2>;
		using CR3_HDSEL	  = bitflag<3>;
		using CR3_NACK	  = bitflag<4>;
		using CR3_SCEN	  = bitflag<5>;
		using CR3_DMAR	  = bitflag<6>;
		using CR3_DMAT	  = bitflag<7>;
		using CR3_RTSE	  = bitflag<8>;
		using CR3_CTSE	  = bitflag<9>;
		using CR3_CTSIE	  = bitflag<10>;
		using CR3_ONEBIT  = bitflag<11>;
		using CR3_OVRDIS  = bitflag<12>;
		using CR3_DDRE	  = bitflag<13>;
		using CR3_DEM	  = bitflag<14>;
		using CR3_DEP	  = bitflag<15>;
		using CR3_SCARCNT = bitfield<17, 3>;
		using CR3_WUS	  = bitfield<20, 2>;
		using CR3_WUFIE	  = bitflag<22>;
		using CR3_TXFTIE  = bitflag<23>;
		using CR3_TCBGTIE = bitflag<24>;
		using CR3_RXFTCFG = bitfield<25, 3>;
		using CR3_RXFTIE  = bitflag<28>;
		using CR3_TXFTCFG = bitfield<29, 3>;

		using BRR_BRR = bitfield<0, 16>;

		using GTPR_PSC = bitfield<0, 8>;
		using GTPR_GT  = bitfield<8, 8>;

		using RTOR_RTO	= bitfield<0, 24>;
		using RTOR_BLEN = bitfield<24, 8>;

		using RQR_ABRRQ = bitflag<0>;
		using RQR_SBKRQ = bitflag<1>;
		using RQR_MMRQ	= bitflag<2>;
		using RQR_RXFRQ = bitflag<3>;
		using RQR_TXFRQ = bitflag<4>;

		using ISR_PE	= bitflag<0>;
		using ISR_FE	= bitflag<1>;
		using ISR_NF	= bitflag<2>;
		using ISR_ORE	= bitflag<3>;
		using ISR_IDLE	= bitflag<4>;
		using ISR_RXNE	= bitflag<5>;
		using ISR_TC	= bitflag<6>;
		using ISR_TXE	= bitflag<7>;
		using ISR_LBDF	= bitflag<8>;
		using ISR_CTSIF = bitflag<9>;
		using ISR_CTS	= bitflag<10>;
		using ISR_RTOF	= bitflag<11>;
		using ISR_EOBF	= bitflag<12>;
		using ISR_UDR	= bitflag<13>;
		using ISR_ABRE	= bitflag<14>;
		using ISR_ABRF	= bitflag<15>;
		using ISR_BUSY	= bitflag<16>;
		using ISR_CMF	= bitflag<17>;
		using ISR_SBKF	= bitflag<18>;
		using ISR_RWU	= bitflag<19>;
		using ISR_WUF	= bitflag<20>;
		using ISR_TEACK = bitflag<21>;
		using ISR_REACK = bitflag<22>;
		using ISR_TXFE	= bitflag<23>;
		using ISR_RXFF	= bitflag<24>;
		using ISR_TCBGT = bitflag<25>;
		using ISR_RXFT	= bitflag<26>;
		using ISR_TXFT	= bitflag<27>;

		using ICR_PECF	  = bitflag<0>;
		using ICR_FECF	  = bitflag<1>;
		using ICR_NCF	  = bitflag<2>;
		using ICR_ORECF	  = bitflag<3>;
		using ICR_IDLECF  = bitflag<4>;
		using ICR_TXFECF  = bitflag<5>;
		using ICR_TCCF	  = bitflag<6>;
		using ICR_TCBGTCF = bitflag<7>;
		using ICR_LBDCF	  = bitflag<8>;
		using ICR_CTSCF	  = bitflag<9>;
		using ICR_RTOCF	  = bitflag<11>;
		using ICR_EOBCF	  = bitflag<12>;
		using ICR_UDRCF	  = bitflag<13>;
		using ICR_CMCF	  = bitflag<17>;
		using ICR_WUCF	  = bitflag<20>;

		using RDR_RDR = bitfield<0, 9>;

		using TDR_TDR = bitfield<0, 9>;

		using PRESC_PRESCALER = bitfield<0, 4>;

		using CR1_RXFNEIE = CR1_RXNEIE;
		using CR1_TXFNFIE = CR1_TXEIE;
		using ISR_NE	  = ISR_NF;
		using ISR_RXFNE	  = ISR_RXNE;
		using ISR_TXFNF	  = ISR_TXE;
		using ICR_NECF	  = ICR_NCF;

		enum stop_bits
		{
			STOP_ONE	  = 0,
			STOP_HALF	  = 1,
			STOP_TWO	  = 2,
			STOP_ONE_HALF = 3
		};

		void set_word_length(uint32_t w)
		{
			switch(w)
			{
				case 7:
					CR1_M0::clr(CR1);
					CR1_M1::set(CR1);
					break;
				case 8:
					CR1_M0::clr(CR1);
					CR1_M1::clr(CR1);
					break;
				case 9:
					CR1_M0::set(CR1);
					CR1_M1::clr(CR1);
					break;
			};
		}

		void set_odd_parity()
		{
			CR1_PCE::set(CR1);
			CR1_PS::set(CR1);
		}

		void set_even_parity()
		{
			CR1_PCE::set(CR1);
			CR1_PS::clr(CR1);
		}

		void set_no_parity()
		{
			CR1_PCE::clr(CR1);
			CR1_PS::clr(CR1);
		}

		void set_msb_first(bool first) { CR2_MSBFIRST::set(CR2, first); }

		void set_pin_swap(bool s) { CR2_SWAP::set(CR2, s); }

		void set_tx_invert(bool i) { CR2_TXINV::set(CR2, i); }

		void set_rx_invert(bool i) { CR2_RXINV::set(CR2, i); }

		void set_stop_bits(stop_bits b) { CR2_STOP::set(CR2, b); }
		void set_dma_rx(bool s) { CR3_DMAR::set(CR3, s); }
		void set_dma_tx(bool s) { CR3_DMAT::set(CR3, s); }
		void set_tccf() { ICR_TCCF::set(ICR); }
		void enable_tx() { CR1_TE::set(CR1); }
		void enable_rx() { CR1_RE::set(CR1); }
		void enable() { CR1_UE::set(CR1); }
		void disable() { CR1_UE::clr(CR1); }

		void set_msb_first() { CR2_MSBFIRST::set(CR2); }
	};

	static_assert(offsetof(reg_usart, CR1) == 0x00, "CR1 offset");
	static_assert(offsetof(reg_usart, CR2) == 0x04, "CR2 offset");
	static_assert(offsetof(reg_usart, CR3) == 0x08, "CR3 offset");
	static_assert(offsetof(reg_usart, BRR) == 0x0C, "BRR offset");
	static_assert(offsetof(reg_usart, GTPR) == 0x10, "GTPR offset");
	static_assert(offsetof(reg_usart, RTOR) == 0x14, "RTOR offset");
	static_assert(offsetof(reg_usart, RQR) == 0x18, "RQR offset");
	static_assert(offsetof(reg_usart, ISR) == 0x1C, "ISR offset");
	static_assert(offsetof(reg_usart, ICR) == 0x20, "ICR offset");
	static_assert(offsetof(reg_usart, RDR) == 0x24, "RDR offset");
	static_assert(offsetof(reg_usart, TDR) == 0x28, "TDR offset");
	static_assert(offsetof(reg_usart, PRESC) == 0x2C, "PRESC offset");
	static_assert(sizeof(reg_usart) == 0x30, "reg_usart size");
	static_assert(reg_usart::CR1_DEDT::MSK == 0x001F0000, "CR1_DEDT MSK");
	static_assert(reg_usart::CR1_DEAT::MSK == 0x03E00000, "CR1_DEAT MSK");
	static_assert(reg_usart::CR2_STOP::MSK == 0x00003000, "CR2_STOP MSK");
	static_assert(reg_usart::CR2_ABRMOD::MSK == 0x00600000, "CR2_ABRMOD MSK");
	static_assert(reg_usart::CR2_RTOEN::BIT == 0x00800000, "CR2_RTOEN BIT");
	static_assert(reg_usart::CR2_ADD::MSK == 0xFF000000, "CR2_ADD MSK");
	static_assert(reg_usart::CR3_RXFTCFG::MSK == 0x0E000000, "CR3_RXFTCFG MSK");
	static_assert(reg_usart::CR3_TXFTCFG::MSK == 0xE0000000, "CR3_TXFTCFG MSK");
	static_assert(reg_usart::BRR_BRR::MSK == 0x0000FFFF, "BRR_BRR MSK");
	static_assert(reg_usart::RTOR_RTO::MSK == 0x00FFFFFF, "RTOR_RTO MSK");
	static_assert(reg_usart::RTOR_BLEN::MSK == 0xFF000000, "RTOR_BLEN MSK");
	static_assert(reg_usart::RDR_RDR::MSK == 0x000001FF, "RDR_RDR MSK");
	static_assert(reg_usart::PRESC_PRESCALER::MSK == 0x0000000F, "PRESC_PRESCALER MSK");

} // namespace lac

/* Copyright (C) Noise Engineering
 * SPDX-License-Identifier: MIT
 */

#pragma once
#include <bug/compiler.h>
#include <utl/bitfield.h>
#include <utl/bitflag.h>
#include <utl/bug.h>

#include <cstdint>

namespace lac
{
	struct reg_f0_spi
	{
		volatile uint32_t CR1;
		volatile uint32_t CR2;
		volatile uint32_t SR;
		volatile uint32_t DR;
		volatile uint32_t CRCPR;
		volatile uint32_t RXCRCR;
		volatile uint32_t TXCRCR;
		volatile uint32_t I2SCFGR;
		volatile uint32_t I2SPR;

		using CR1_CPHA	   = bitflag<0>;
		using CR1_CPOL	   = bitflag<1>;
		using CR1_MSTR	   = bitflag<2>;
		using CR1_BR	   = bitfield<3, 3>;
		using CR1_SPE	   = bitflag<6>;
		using CR1_LSBFIRST = bitflag<7>;
		using CR1_SSI	   = bitflag<8>;
		using CR1_SSM	   = bitflag<9>;
		using CR1_RXONLY   = bitflag<10>;
		using CR1_CRCL	   = bitflag<11>;
		using CR1_CRCNEXT  = bitflag<12>;
		using CR1_CRCEN	   = bitflag<13>;
		using CR1_BIDIOE   = bitflag<14>;
		using CR1_BIDIMODE = bitflag<15>;

		using CR2_RXDMAEN = bitflag<0>;
		using CR2_TXDMAEN = bitflag<1>;
		using CR2_SSOE	  = bitflag<2>;
		using CR2_NSSP	  = bitflag<3>;
		using CR2_FRF	  = bitflag<4>;
		using CR2_ERRIE	  = bitflag<5>;
		using CR2_RXNEIE  = bitflag<6>;
		using CR2_TXEIE	  = bitflag<7>;
		using CR2_DS	  = bitfield<8, 4>;
		using CR2_FRXTH	  = bitflag<12>;
		using CR2_LDMA_RX = bitflag<13>;
		using CR2_LDMA_TX = bitflag<14>;

		using SR_RXNE	= bitflag<0>;
		using SR_TXE	= bitflag<1>;
		using SR_CHSIDE = bitflag<2>;
		using SR_UDR	= bitflag<3>;
		using SR_CRCERR = bitflag<4>;
		using SR_MODF	= bitflag<5>;
		using SR_OVR	= bitflag<6>;
		using SR_BSY	= bitflag<7>;
		using SR_FRE	= bitflag<8>;
		using SR_FRLVL	= bitfield<9, 2>;
		using SR_FTLVL	= bitfield<11, 2>;

		using DR_DR = bitfield<0, 16>;

		using CRCPR_CRCPOLY = bitfield<0, 16>;

		using RXCRCR_RXCRC = bitfield<0, 16>;

		using TXCRCR_TXCRC = bitfield<0, 16>;

		using I2SCFGR_CHLEN	  = bitflag<0>;
		using I2SCFGR_DATLEN  = bitfield<1, 2>;
		using I2SCFGR_CKPOL	  = bitflag<3>;
		using I2SCFGR_I2SSTD  = bitfield<4, 2>;
		using I2SCFGR_PCMSYNC = bitflag<7>;
		using I2SCFGR_I2SCFG  = bitfield<8, 2>;
		using I2SCFGR_I2SE	  = bitflag<10>;
		using I2SCFGR_I2SMOD  = bitflag<11>;

		using I2SPR_I2SDIV = bitfield<0, 8>;
		using I2SPR_ODD	   = bitflag<8>;
		using I2SPR_MCKOE  = bitflag<9>;

		void wait_rxne()
		{
			while(!SR_RXNE::get(SR))
				;
		}

		template <typename rcc_t, uint32_t sclk_freq, bool hard_nss, bool clk_polarity>
		void init(uint32_t data_size = 8)
		{
			rcc_t rcc;

			set_master(hard_nss, clk_polarity);
			set_br(rcc.get_hz_pclk(), sclk_freq);
			set_data_size(data_size);
			enable();
		}

		void set_master(bool hard_nss, bool clk_polarity)
		{
			if(!hard_nss)
			{ // CS pin must be GPIO not AF
				CR1_SSM::set(CR1);
				CR1_SSI::set(CR1);
				CR1_CPHA::set(CR1);
				CR2_NSSP::clr(CR2);
				CR2_SSOE::clr(CR2);
			}
			else
			{
				CR1_SSM::clr(CR1);
				CR1_SSI::clr(CR1);
				CR1_CPHA::clr(CR1);
				CR2_NSSP::set(CR2);
				CR2_SSOE::set(CR2);
			}

			CR1_CPOL::set(CR1, clk_polarity);

			CR1_MSTR::set(CR1);
		}

		void set_br(uint32_t apb_clk_hz, uint32_t desired_hz)
		{
			lac_assert(desired_hz < apb_clk_hz);

			uint32_t br_value = 8;

			for(uint32_t i = 0; i < 8; i++)
			{
				uint32_t brs = 2 << i;

				if(desired_hz >= apb_clk_hz / brs)
				{
					br_value = i;
					break;
				}
			}

			CR1_BR::set(CR1, br_value);
		}

		void set_data_size(uint32_t size)
		{
			lac_assert(size >= 4 && size <= 16);
			CR2_DS::set(CR2, size - 1);
			CR2_FRXTH::set(CR2);
		}

		uint8_t rxfifo_lvl() { return (uint8_t)SR_FRLVL::get(SR); }
		uint8_t txfifo_lvl() { return (uint8_t)SR_FTLVL::get(SR); }

		void enable_dma()
		{
			CR2_TXDMAEN::set(CR2);
			CR2_RXDMAEN::set(CR2);
		}

		void disable_dma()
		{
			CR2_TXDMAEN::clr(CR2);
			CR2_RXDMAEN::clr(CR2);
		}

		void write8(uint8_t data) { *((volatile uint8_t*)(volatile void*)&DR) = data; }

		void write16(uint16_t data)
		{
			volatile uint32_t* dr  = &DR;
			volatile void*	   vdr = (volatile void*)dr;
			volatile uint16_t* wdr = (volatile uint16_t*)vdr;

			*wdr = data;
		}

		uint8_t read8()
		{
			volatile uint8_t fifo_rx = *(volatile uint8_t*)&DR;
			return fifo_rx;
		}

		void enable()
		{
			lac_assert(!SR_FRLVL::get(SR));
			CR1_SPE::set(CR1);
		}

		void disable()
		{
			while(is_busy())
				;
			flush_dr();
			CR1_SPE::clr(CR1);
			lac_assert(!SR_FRLVL::get(SR));
		}

		void flush_dr()
		{
			volatile uint32_t fifo_rx = 0;

			bug::ignore(fifo_rx);

			while(SR_FRLVL::get(SR))
			{
				fifo_rx = *(volatile uint32_t*)&DR;
			}
		}

		uint8_t get_dr()
		{
			volatile uint8_t fifo_rx = *(volatile uint8_t*)&DR;
			return fifo_rx;
		}

		void enable_rxirq()
		{
			flush_dr();
			CR2_RXNEIE::set(CR2);
		}

		void enable_txirq() { CR2_TXEIE::set(CR2); }

		void disable_rxirq()
		{
			flush_dr();
			CR2_RXNEIE::clr(CR2);
		}

		void disable_txirq() { CR2_TXEIE::clr(CR2); }

		bool is_busy() { return SR_BSY::get(SR); }
		bool tx_empty() { return SR_TXE::get(SR); }
		bool rx_not_empty() { return SR_RXNE::get(SR); }

		void drain()
		{
			while(rx_not_empty())
			{
				get_dr();
			}
		}

		void wait_txe() { SR_TXE::wait(SR); }
		void wait_busy() { SR_BSY::wait(SR); }
	};
} // namespace lac
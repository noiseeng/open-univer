/* Copyright (C) Noise Engineering
 * SPDX-License-Identifier: MIT
 */

#pragma once

#include <cstdint>

#include "per_f0_dma.h"
#include "reg_f0_dma.h"
#include "reg_f0_spi.h"
#include <bug/eabi.h>
#include <mcu/stm/stm32/reg_gpio.h>
#include <utl/bug.h>

namespace lac
{
	template <typename mcu_t,
			  uint32_t port,
			  typename spi_mosi,
			  typename spi_miso,
			  typename spi_clk,
			  typename spi_nss,
			  uint32_t		  sclk_freq		 = 24000000, //this is maximum
			  bool			  unused		 = false,
			  bool			  cs_polarity	 = false, // latch level is LOW
			  bool			  clock_polarity = false,
			  f0_dma_priority dma_priority	 = F0_DMA_PRIORITY_LOW>
	struct per_f0_spi
	{
		using rcc_t = typename mcu_t::rcc_t;

		using gpio_nss_t = spi_nss;

		constexpr static bool hardware_cs = spi_nss::ALT != GPIO_NOT_ALT;

		constexpr static f0_dma_channel get_dmatx_channel() { return mcu_t::get_spi_dma_req_tx(port); }

		constexpr static f0_dma_channel get_dmarx_channel() { return mcu_t::get_spi_dma_req_rx(port); }

		using dma_tx = per_f0_dma<mcu_t,
								  mcu_t::DMA1,
								  get_dmatx_channel(),
								  dma_priority,
								  uint8_t,
								  uint8_t,
								  reg_f0_dma_channel::DMA_M2P,
								  false>;

		using dma_rx = per_f0_dma<mcu_t,
								  mcu_t::DMA1,
								  get_dmarx_channel(),
								  dma_priority,
								  uint8_t,
								  uint8_t,
								  reg_f0_dma_channel::DMA_P2M,
								  false>;

		const static uint32_t valid_port = port == mcu_t::SPI1 || port == mcu_t::SPI2;
		static_assert(port != 0, "specified port does not exist");
		static_assert(valid_port, "specified port does not exist");
		static_assert(hardware_cs == (spi_nss::ALT != GPIO_NOT_ALT),
					  "CS condition failed: if using hardware CS, CS pin must "
					  "be GPIO AF");

		const static uint32_t PORT = port;

		static reg_f0_spi *reg() { return (reg_f0_spi *)PORT; }

		void init(uint32_t transfer_bit_size = 8)
		{
			spi_nss::init_out();
			unlatch();

			spi_clk::init_out();
			spi_mosi::init_out();
			spi_miso::init_in();

			reg()->disable();

			mcu_t::template enable_clock<port>();

			reg()->init<rcc_t, sclk_freq, hardware_cs, clock_polarity>(transfer_bit_size);
			reg()->enable_dma();
		}

		void deinit()
		{
			spi_clk::init_in();
			spi_mosi::init_in();
			spi_miso::init_in();
		}

		per_f0_spi() { init(); }

		void latch()
		{
			if constexpr(!hardware_cs)
			{
				spi_nss::set(cs_polarity);
			}
		}

		void unlatch()
		{
			if constexpr(!hardware_cs)
			{
				spi_nss::set(!cs_polarity);
			}
		}

		bool busy() const { return reg()->is_busy() || dma_tx::get_channel()->get_remain(); }

		bool pol_check()
		{
			if(!busy())
			{
				unlatch();
				return true;
			}
			return false;
		}

		void blk_send(uint8_t data)
		{
			wait_busy();
			unlatch();
			latch();
			reg()->wait_txe();
			reg()->write8(data);
			wait_busy();
			unlatch();
		};

		void blk_send(uint8_t a, uint8_t b)
		{
			wait_busy();
			unlatch();
			latch();
			reg()->wait_txe();
			reg()->write8(a);
			reg()->wait_txe();
			reg()->write8(b);
			wait_busy();
			unlatch();
		};

		void blk_send(uint8_t a, uint8_t b, uint8_t c)
		{
			wait_busy();
			unlatch();
			latch();
			reg()->wait_txe();
			reg()->write8(a);
			reg()->wait_txe();
			reg()->write8(b);
			reg()->wait_txe();
			reg()->write8(c);
			wait_busy();
			unlatch();
		};

		void blk_send(uint32_t count, const uint8_t *data)
		{
			wait_busy();
			unlatch();
			latch();
			for(uint32_t i = 0; i < count; i++)
			{
				reg()->wait_txe();
				reg()->write8(data[i]);
			}
			wait_busy();
			unlatch();
		};

		void blk_recv(uint32_t count, uint8_t *data)
		{
			wait_busy();
			unlatch();
			latch();
			for(uint32_t i = 0; i < count; i++)
			{
				reg()->wait_rxne();
				data[i] = reg()->read8();
			}
			wait_busy();
			unlatch();
		};

		void blk_send_recv(uint32_t count, const uint8_t *send, uint8_t *recv)
		{
			wait_busy();
			unlatch();
			latch();
			for(uint32_t i = 0; i < count; i++)
			{
				reg()->wait_txe();
				reg()->write8(send[i]);
				reg()->wait_rxne();
				recv[i] = reg()->read8();
			}
			wait_busy();
			unlatch();
		};

		static void wait_busy()
		{
			while(reg()->is_busy()) {}
		}

		bool pol_send(uint32_t count, const uint8_t *data)
		{
			if(pol_check())
			{
				unlatch();
				latch();
				dma_tx::start(&(reg()->DR), (void *)data, count);
				return true;
			}
			return false;
		}

		void pol_send_no_nss(uint32_t count, const uint8_t *data) { dma_tx::start(&(reg()->DR), (void *)data, count); }

		bool pol_send(uint8_t data)
		{
			if(pol_check())
			{
				unlatch();
				latch();
				reg()->wait_txe();
				reg()->write8(data);
				return true;
			}
			return false;
		}

		bool pol_send(uint16_t data)
		{
			if(pol_check())
			{
				unlatch();
				latch();
				reg()->wait_txe();
				reg()->write16(data);
				return true;
			}
			return false;
		}

		bool pol_send_recv(uint32_t count, const uint8_t *send, uint8_t *recv)
		{
			if(pol_check())
			{
				unlatch();
				latch();
				reg()->drain();
				dma_rx::start(&(reg()->DR), (void *)recv, count);
				dma_tx::start(&(reg()->DR), (void *)send, count);
				return true;
			}
			return false;
		};

		void pol_recv(uint32_t count, uint8_t *recv)
		{
			lac_assert(pol_check());

			unlatch();
			latch();

			reg()->drain();
			dma_rx::start(&(reg()->DR), (void *)recv, count);
		}

		void pol_send_recv_no_nss(uint32_t count, const uint8_t *send, uint8_t *recv)
		{
			reg()->drain();
			dma_rx::start(&(reg()->DR), (void *)recv, count);
			dma_tx::start(&(reg()->DR), (void *)send, count);
		}

		void pol_recv_no_nss(uint32_t count, uint8_t *recv)
		{
			reg()->drain();
			dma_rx::start(&(reg()->DR), (void *)recv, count);
			dma_tx::start(&(reg()->DR), (void *)recv, count);
		}
	};
} // namespace lac

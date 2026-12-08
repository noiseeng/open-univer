/* Copyright (C) Noise Engineering
 * SPDX-License-Identifier: MIT
 */

#pragma once
#include <cstdint>
#include <mcu/arm/mcu_arm_v6m.h>
#include <mcu/arm/reg_v6m_nvic.h>
#include <mcu/arm/scope_disable_irq.h>
#include <usb/usb_client.h>
#include <usb/usb_state.h>
#include <utl/bug.h>

#include "reg_f0_usb.h"
#include "reg_f0_usb_pma.h"
#include <usb/usb_defs.h>

namespace lac
{
	template <typename mcu_t>
	struct per_f0_usb
	{
		using rcc_t	  = typename mcu_t::rcc_t;
		using timer_t = typename mcu_t::tim2_t;
		using this_t  = per_f0_usb<mcu_t>;

		const static uint32_t MAX_USB_SIZE = 32;

		using irq_guard_t = scope_disable_irq<mcu_arm_v6m>;

		static reg_f0_usb*		 reg() { return (reg_f0_usb*)mcu_t::USB; }
		static reg_f0_usb_pma*	 pma() { return (reg_f0_usb_pma*)mcu_t::USB_PMA; }
		static volatile uint8_t* raw() { return (uint8_t*)mcu_t::USB_PMA; }

		uint32_t pma_alloc = reg_f0_usb_pma::PMA_START;

		void reset_allocate_pma() { pma_alloc = reg_f0_usb_pma::PMA_START; }

		uint32_t allocate_pma(uint32_t amt)
		{
			uint32_t s = pma_alloc;
			pma_alloc += amt;
			lac_assert(pma_alloc < reg_f0_usb_pma::PMA_END);
			return s;
		}

		usb_client* client;

		static constexpr void irq_thunk() {}

		void init(usb_client* cl)
		{
			client = cl;

			auto c = rcc_t::reg();

			c->enable_hsi48();
			c->set_src_usb(reg_f0_rcc::SRC_USB_HSI48);
			c->reset_usb();
			c->enable_usb();
			c->enable_crs();

			mcu_t::get_crs()->init_usbsof();

			auto u = reg();

			enable_phy();
			u->irq_clr_all();

			u->irq_enable_reset();
			u->irq_enable_ctr();

			mcu_t::get_nvic()->enable_irq(mcu_t::irq_t::IRQ_USB);

			u->enable_dppu();
		}

		void enable_phy()
		{
			reg_f0_usb::CNTR_PDWN::clr(reg()->CNTR);
			timer_t::delay_ms(2);
			reg_f0_usb::CNTR_FRES::clr(reg()->CNTR);
		}

		bool has_address() const { return reg()->get_address() != 0; }

		bool is_suspended() const { return reg()->is_suspended(); }

		const uint8_t* get_buffer_rx(uint32_t ep) { return pma()->get_raw_rx(ep); }

		uint32_t get_count_rx(uint32_t ep) const { return pma()->get_count_rx(ep); }

		uint32_t get_count_tx(uint32_t ep) const { return pma()->get_count_tx(ep); }

		void setup_control_endpoint(uint32_t addr_tx, uint32_t count_tx, uint32_t addr_rx, uint32_t count_rx)
		{
			pma()->setup(0, addr_tx, count_tx, addr_rx, count_rx);
			reg()->setup_endpoint(0, reg_f0_usb::TYPE_CONTROL, addr_tx, count_tx, addr_rx, count_rx);
		}

		void setup_interrupt_endpoint(uint32_t idx, uint32_t addr_tx, uint32_t count_tx, uint32_t addr_rx, uint32_t count_rx)
		{
			lac_assert(idx > 0 && idx <= 3);

			pma()->setup(idx, addr_tx, count_tx, addr_rx, count_rx);
			reg()->setup_endpoint(idx, reg_f0_usb::TYPE_INTERRUPT, addr_tx, count_tx, addr_rx, count_rx);
		}

		void reset()
		{
			reset_allocate_pma();

			auto u = reg();

			pma()->clear();

			setup_control_endpoint(allocate_pma(MAX_USB_SIZE), MAX_USB_SIZE, allocate_pma(MAX_USB_SIZE), MAX_USB_SIZE);
			u->set_rx_valid(0);
			u->set_tx_nak(0);

			for(uint32_t i = 0; i < client->interrupt_endpoint_count; i++)
			{
				setup_interrupt_endpoint(
					i + 1, allocate_pma(MAX_USB_SIZE), MAX_USB_SIZE, allocate_pma(MAX_USB_SIZE), MAX_USB_SIZE);
				u->set_rx_valid(i + 1);
				u->set_tx_nak(i + 1);
			}

			u->enable_usb();
		}

		void set_rx_valid(uint32_t ep) const { reg()->set_rx_valid(ep); }

		bool get_rx_valid(uint32_t ep) const { return reg()->get_rx_valid(ep); }

		uint32_t pending_address = 0;

		static void set_address(void* ctx, uint32_t addr) { ((this_t*)ctx)->set_address(addr); }

		void set_address(uint32_t addr) { pending_address = addr; }

		void send_part(usb_endpoint& ep)
		{
			lac_assert(ep.state == USB_EP_BUSY);

			uint32_t remain = ep.sent < ep.size ? ep.size - ep.sent : 0;
			uint32_t size	= remain > MAX_USB_SIZE ? MAX_USB_SIZE : remain;

			lac_assert_align(ep.sent, 2);
			lac_assert(reg()->get_tx_nak(ep.id));

			const uint8_t* data = ep.data + ep.sent;

			pma()->set_tx(ep.id, size, data);
			reg()->set_tx_valid(ep.id);

			ep.sent += size;
		}

		void set_rx_valid(uint32_t ep) { reg()->set_rx_valid(ep); }
		void set_rx_nak(uint32_t ep) { reg()->set_rx_nak(ep); }
		void set_tx_valid(uint32_t ep) { reg()->set_tx_valid(ep); }
		void set_tx_nak(uint32_t ep) { reg()->set_tx_nak(ep); }

		void reset_data_toggle(uint32_t ep_addr)
		{
			uint32_t ep = ep_addr & 0x0F;
			if(ep > client->interrupt_endpoint_count)
			{
				return;
			}
			if(ep_addr & 0x80)
			{
				reg()->clr_dtog_tx(ep);
			}
			else
			{
				reg()->clr_dtog_rx(ep);
			}
		}

		// protocol STALL on EP0 (unsupported control request). SETUP packets are
		// still ACKed in STALL state; the setup flow re-arms both directions.
		void stall_ep0()
		{
			reg()->set_tx_stall(0);
			reg()->set_rx_stall(0);
		}

		uint32_t get_data_count(uint32_t ep) const { return reg()->get_rx_nak(ep) ? get_count_rx(ep) : 0; }

		const uint8_t* get_buffer_rx(uint32_t ep) const { return pma()->get_raw_rx(ep); }

		void set_ep_rx(uint32_t ep) { reg()->set_rx_valid(ep); }

		void irq()
		{
			auto* r = reg();

			if(r->irq_get_ctr())
			{
				uint32_t ep = r->irq_get_ep();
				uint32_t dr = r->irq_get_dir();

				if(dr)
				{
					const bool	   setup = reg()->is_setup(ep);
					const uint32_t count = get_count_rx(ep);
					const uint8_t* data	 = get_buffer_rx(ep);

					if(setup)
					{
						lac_assert(ep == 0);
						client->setup(count, data);
					}
					else
					{
						if(count)
						{
							client->recv(ep, count, data);
						}
					}

					r->clr_ep_ctr_rx(ep);
				}
				else
				{
					uint32_t count = get_count_tx(ep);
					client->sent(ep, count);

					if(ep == 0 && pending_address)
					{
						//have to wait for the set addr ACK to finish before
						//actually changing address
						reg()->set_address(pending_address);
						pending_address = 0;
					}
					r->clr_ep_ctr_tx(ep);
				}
			}

			if(r->irq_get_reset())
			{
				reset();
				client->reset();
				r->irq_clr_reset();
			}

			if(r->irq_get_susp())
			{
				r->irq_clr_susp();
			}
		}
	};
}; // namespace lac
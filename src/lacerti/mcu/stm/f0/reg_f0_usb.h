/* Copyright (C) Noise Engineering
 * SPDX-License-Identifier: MIT
 */

#pragma once
#include <cstdint>
#include <utl/bitfield.h>
#include <utl/bitflag.h>
#include <utl/bug.h>

namespace lac
{
	struct reg_f0_usb
	{
		enum
		{
			STATUS_DISABLED,
			STATUS_STALL,
			STATUS_NAK,
			STATUS_VALID
		};

		enum
		{
			TYPE_BULK,
			TYPE_CONTROL,
			TYPE_ISO,
			TYPE_INTERRUPT
		};

		volatile uint32_t EPnR[8];
		volatile uint32_t pad[0x10 - 0x08];
		volatile uint32_t CNTR;
		volatile uint32_t ISTR;
		volatile uint32_t FNR;
		volatile uint32_t DADDR;
		volatile uint32_t BTABLE;
		volatile uint32_t LPMCSR;
		volatile uint32_t BCDR;

		using CNTR_CTRM		= bitflag<15>;
		using CNTR_PMAOVRM	= bitflag<14>;
		using CNTR_ERRM		= bitflag<13>;
		using CNTR_WKUPM	= bitflag<12>;
		using CNTR_SUSPM	= bitflag<11>;
		using CNTR_RESETM	= bitflag<10>;
		using CNTR_SOFM		= bitflag<9>;
		using CNTR_ESOFM	= bitflag<8>;
		using CNTR_L1REQM	= bitflag<7>;
		using CNTR_L1RESUME = bitflag<5>;
		using CNTR_RESUME	= bitflag<4>;
		using CNTR_FSUSP	= bitflag<3>;
		using CNTR_LP_MODE	= bitflag<2>;
		using CNTR_PDWN		= bitflag<1>;
		using CNTR_FRES		= bitflag<0>;
		using CNTR_ALL_IRQ	= bitfield<7, 9>;

		using ISTR_CTR	   = bitflag<15>;
		using ISTR_PMAOVR  = bitflag<14>;
		using ISTR_ERR	   = bitflag<13>;
		using ISTR_WKUP	   = bitflag<12>;
		using ISTR_SUSP	   = bitflag<11>;
		using ISTR_RESET   = bitflag<10>;
		using ISTR_SOF	   = bitflag<9>;
		using ISTR_ESOF	   = bitflag<8>;
		using ISTR_L1REQ   = bitflag<7>;
		using ISTR_DIR	   = bitflag<4>;
		using ISTR_EP_ID   = bitfield<0, 4>;
		using ISTR_ALL_IRQ = bitfield<7, 8>;

		using FNR_RXDP = bitflag<15>;
		using FNR_RXDM = bitflag<14>;
		using FNR_LCK  = bitflag<13>;
		using FNR_LSOF = bitfield<11, 2>;
		using FNR_FN   = bitfield<0, 11>;

		using DADDR_EF	= bitflag<7>;
		using DADDR_ADD = bitfield<0, 7>;

		using BTABLE_BTABLE = bitfield<3, 13>;

		using LPMCSR_BESL	 = bitfield<4, 4>;
		using LPMCSR_REMWAKE = bitflag<3>;
		using LPMCSR_LPMACK	 = bitflag<1>;
		using LPMCSR_LPMEN	 = bitflag<0>;

		using BCDR_DPPU	  = bitflag<15>;
		using BCDR_PS2DET = bitflag<7>;
		using BCDR_SDET	  = bitflag<6>;
		using BCDR_PDET	  = bitflag<5>;
		using BCDR_DCDET  = bitflag<4>;
		using BCDR_SDEC	  = bitflag<3>;
		using BCDR_PDEN	  = bitflag<2>;
		using BCDR_DCDEN  = bitflag<1>;
		using BCDR_BCDEN  = bitflag<0>;

		using EPNR_CTR_RX  = bitflag<15>;	  // 0 clr 1 nop : 1
		using EPNR_DTOG_RX = bitflag<14>;	  // 0 nop 1 tog : 0
		using EPNR_STAT_RX = bitfield<12, 2>; // 0 nop 1 tog : 0
		using EPNR_SETUP   = bitflag<11>;	  // 0 nop 1 nop : 0
		using EPNR_EP_TYPE = bitfield<9, 2>;  // 0 clr 1 set : x
		using EPNR_EP_KIND = bitflag<8>;	  // 0 clr 1 set : x
		using EPNR_CTR_TX  = bitflag<7>;	  // 0 clr 1 nop : 1
		using EPNR_DTOG_TX = bitflag<6>;	  // 0 nop 1 tog : 0
		using EPNR_STAT_TX = bitfield<4, 2>;  // 0 nop 1 tog : 0
		using EPNR_EA	   = bitfield<0, 4>;  // 0 clr 1 set : x

		void enable_usb()
		{
			DADDR_ADD::set(DADDR, 0);
			DADDR_EF::set(DADDR);
		}

		void	 set_address(uint32_t addr) { DADDR_ADD::set(DADDR, addr); }
		uint32_t get_address() const { return DADDR_ADD::get(DADDR); }

		bool is_suspended() const { return ISTR_SUSP::get(ISTR); }

		void enable_dppu() { BCDR_DPPU::set(BCDR); }

		void irq_clr_all() { ISTR = 0; }

		bool irq_get_err() const { return ISTR_ERR::get(ISTR) != 0; }
		void irq_clr_err() { ISTR = ISTR_ERR::MASK; }
		void irq_enable_err() { CNTR_ERRM::set(CNTR); }

		bool irq_get_susp() const { return ISTR_SUSP::get(ISTR); }
		void irq_clr_susp() { return ISTR_SUSP::clr(ISTR); }

		bool irq_get_ctr() const { return ISTR_CTR::get(ISTR); }
		void irq_enable_ctr() { CNTR_CTRM::set(CNTR); }

		bool irq_get_reset() const { return ISTR_RESET::get(ISTR) != 0; }
		void irq_clr_reset() { ISTR = ISTR_RESET::MASK; }
		void irq_enable_reset() { CNTR_RESETM::set(CNTR); }

		uint32_t irq_get_ep() const { return ISTR_EP_ID::get(ISTR); }
		uint32_t irq_get_dir() const { return ISTR_DIR::get(ISTR); }

		uint32_t get_epnr_invar(uint32_t value) const
		{
			uint32_t ea = EPNR_EA::get(value);
			uint32_t ty = EPNR_EP_TYPE::get(value);
			uint32_t ki = EPNR_EP_KIND::get(value);

			return EPNR_EA::val(ea) | EPNR_EP_TYPE::val(ty) | EPNR_EP_KIND::val(ki) | EPNR_CTR_RX::BIT | EPNR_CTR_TX::BIT;
		}

		void set_tx_status(volatile uint32_t& epnr, uint32_t status)
		{
			const uint32_t val = epnr;

			if(EPNR_STAT_TX::get(val) != status)
			{
				const uint32_t cur = EPNR_STAT_TX::get(val);
				const uint32_t x   = cur ^ status;

				epnr = EPNR_STAT_TX::val(x) | get_epnr_invar(val);

				lac_assert(EPNR_STAT_TX::get(epnr) == status || EPNR_CTR_TX::get(epnr) || irq_get_reset());
			}
		}

		void set_rx_status(volatile uint32_t& epnr, uint32_t status)
		{
			const uint32_t val = epnr;

			if(EPNR_STAT_RX::get(val) != status)
			{
				const uint32_t cur = EPNR_STAT_RX::get(val);
				const uint32_t x   = cur ^ status;
				const uint32_t set = EPNR_STAT_RX::val(x) | get_epnr_invar(val);

				epnr = set;

				lac_assert(EPNR_STAT_RX::get(epnr) == status || EPNR_CTR_RX::get(epnr) || irq_get_reset());
			}
		}

		uint32_t get_rx_status(uint32_t ep) const { return EPNR_STAT_RX::get(EPnR[ep]); }

		bool get_rx_valid(uint32_t ep) const { return EPNR_STAT_RX::get(EPnR[ep]) == STATUS_VALID; }
		bool get_rx_nak(uint32_t ep) const { return EPNR_STAT_RX::get(EPnR[ep]) == STATUS_NAK; }
		void set_rx_valid(uint32_t ep) { set_rx_status(EPnR[ep], STATUS_VALID); }
		void set_rx_nak(uint32_t ep) { set_rx_status(EPnR[ep], STATUS_NAK); }

		bool get_tx_nak(uint32_t ep) const { return EPNR_STAT_TX::get(EPnR[ep]) == STATUS_NAK; }
		void set_tx_valid(uint32_t ep) { set_tx_status(EPnR[ep], STATUS_VALID); }
		void set_tx_nak(uint32_t ep) { set_tx_status(EPnR[ep], STATUS_NAK); }
		void set_tx_stall(uint32_t ep) { set_tx_status(EPnR[ep], STATUS_STALL); }
		void set_rx_stall(uint32_t ep) { set_rx_status(EPnR[ep], STATUS_STALL); }

		void clr_ep_ctr_rx(uint32_t ep)
		{
			volatile uint32_t& epnr = EPnR[ep];
			epnr					= get_epnr_invar(epnr) & (~EPNR_CTR_RX::BIT);
		}

		void clr_ep_ctr_tx(uint32_t ep)
		{
			volatile uint32_t& epnr = EPnR[ep];
			epnr					= get_epnr_invar(epnr) & (~EPNR_CTR_TX::BIT);
		}

		void clr_dtog_tx(uint32_t ep)
		{
			const uint32_t val = EPnR[ep];
			if(EPNR_DTOG_TX::get(val))
			{
				EPnR[ep] = get_epnr_invar(val) | EPNR_DTOG_TX::BIT;
			}
		}

		void clr_dtog_rx(uint32_t ep)
		{
			const uint32_t val = EPnR[ep];
			if(EPNR_DTOG_RX::get(val))
			{
				EPnR[ep] = get_epnr_invar(val) | EPNR_DTOG_RX::BIT;
			}
		}

		void set_ea(uint32_t ep, uint32_t ea)
		{
			volatile uint32_t& epnr = EPnR[ep];

			epnr = EPNR_EA::val(ea) | get_epnr_invar(epnr);
		}

		bool is_setup(uint32_t ep) const { return EPNR_SETUP::get(EPnR[ep]); }

		void
		setup_endpoint(uint32_t idx, uint32_t type, uint32_t addr_tx, uint32_t count_tx, uint32_t addr_rx, uint32_t count_rx)
		{
			lac_assert_fancy(idx < 8);
			lac_assert_fancy(idx == 0 ? type == TYPE_CONTROL : type != TYPE_CONTROL);

			EPNR_EP_TYPE::set(EPnR[idx], type);
			lac_assert(EPNR_EP_TYPE::get(EPnR[idx]) == type);

			EPNR_EA::set(EPnR[idx], idx);

			set_ea(idx, idx);

			if(EPNR_DTOG_TX::get(EPnR[idx]))
			{
				EPNR_DTOG_TX::set(EPnR[idx]);
			}

			if(EPNR_DTOG_RX::get(EPnR[idx]))
			{
				EPNR_DTOG_RX::set(EPnR[idx]);
			}

			lac_assert(EPNR_DTOG_RX::get(EPnR[idx]) == 0);
			lac_assert(EPNR_DTOG_TX::get(EPnR[idx]) == 0);
			lac_assert(EPNR_EA::get(EPnR[idx]) == idx);
		}

		void clr_esof() { ISTR_ESOF::clr(ISTR); }

		bool get_esof() { return ISTR_ESOF::get(ISTR) != 0; }
	};

} // namespace lac
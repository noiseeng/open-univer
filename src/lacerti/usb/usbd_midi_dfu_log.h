/* Copyright (C) Noise Engineering
 * SPDX-License-Identifier: MIT
 */

#pragma once

#include "usbd.h"
#include "usbd_core.h"
#include "usbd_dfu.h"
#include "usbd_dfu_log.h"
#include "usbd_midi.h"
#include "usbd_str16.h"
#include "usbd_string_const.h"
#include "usbd_string_literal.h"
#include <array>
#include <bug/compiler.h>
#include <stdint.h>

#pragma pack(push, 1)

namespace lac
{
	template <uint16_t MAX_PACKET>
	struct usbd_midi_dfu_runtime_log_config
	{
		static constexpr uint8_t MIDI_EP   = 1;
		static constexpr uint8_t DFU_IFACE = 2;
		static constexpr uint8_t LOG_IFACE = 3;
		static constexpr uint8_t LOG_EP	   = 2;

		usbd_config config = {
			.wTotalLength
			= (uint16_t)(sizeof(usbd_config) + sizeof(usbd_midi_function_t<0, 1, MIDI_EP, MAX_PACKET>) + sizeof(usbd_interface)
						 + sizeof(usb_dfu_descriptor) + sizeof(usbd_log_function<MAX_PACKET, LOG_IFACE, LOG_EP>)),
			.bNumInterfaces = 4,
		};

		usbd_midi_function_t<0, 1, MIDI_EP, MAX_PACKET> midi = {};

		usbd_interface dfu_iface = usbd_dfu_runtime_iface<DFU_IFACE>;

		usb_dfu_descriptor dfu = {};

		usbd_log_function<MAX_PACKET, LOG_IFACE, LOG_EP> log = {};
	} bug_packed;

	template <usbd_device DEV, uint16_t PACKET, usbd_str16 MIDI_NAME>
	struct usbd_midi_dfu_runtime_log
	{
		using conf_t = usbd_midi_dfu_runtime_log_config<PACKET>;

		constexpr static bool					COMPOSITE_WINUSB = true;
		constexpr static std::array<uint8_t, 2> WINUSB_IFACES	 = {conf_t::DFU_IFACE, conf_t::LOG_IFACE};
		constexpr static uint16_t				MAX_PACKET		 = PACKET;
		constexpr static uint8_t				MIDI_EP			 = conf_t::MIDI_EP;
		constexpr static uint8_t				LOG_EP			 = conf_t::LOG_EP;

		constexpr static usbd_device				 dev	  = DEV;
		constexpr static conf_t						 conf	  = {};
		constexpr static const char16_t*			 cstr_log = u"Log";
		constexpr static usbd_string_const<cstr_log> str_log  = {};
		constexpr static usbd_descriptors			 desc	  = {&dev, {&conf.config, 0, 0, 0}, 1};

		template <class usb_t>
		void init(usb_t& usb)
		{
			const static usbd_string_literal<MIDI_NAME> str_midi = {};
			usb.set_string(USBD_STRID_IFACE0, str_midi.get_string());
			usb.set_string(USBD_STRID_IFACE2, str_log.get_string());
			usb.set_descriptors(&desc);
			usb.set_data_endpoint_count(2);
			usb.dfu->dfu_iface = conf.dfu_iface.bInterfaceNumber;
		}
	};

} // namespace lac

#pragma pack(pop)

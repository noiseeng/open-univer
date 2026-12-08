/* Copyright (C) Noise Engineering
 * SPDX-License-Identifier: MIT
 */

#pragma once

#include <cstdint>
#include <mcu/stm/f0/per_f0_usb.h>
#include <mcu/stm/f072/mcu_f072.h>
#include <usb/usb_audio_handler_none.h>
#include <usb/usb_device.h>
#include <usb/usb_dfu_runtime.h>
#include <usb/usb_log.h>
#include <usb/usbd_str16.h>
#include <utl/log_default.h>

namespace lac
{
	struct mcu_f072_usb : mcu_f072
	{
		static constexpr void wire_usb_irq(void (*)()) {}
	};

	template <typename descr_t, usbd_str16 PROD>
	struct per_f072_usb_log
	{
		using device_t = usb_device<mcu_f072_usb, descr_t, PROD, true, usb_audio_handler_none, usb_dfu_runtime>;

		static_assert(descr_t::MAX_PACKET == mcu_f072_usb::usb_per_t::MAX_USB_SIZE);
		static_assert(descr_t::dev.bMaxPacketSize == mcu_f072_usb::usb_per_t::MAX_USB_SIZE);

		static constexpr uint32_t DETACH_MS = 20;

		device_t									  device = {};
		usb_dfu_runtime								  dfu	 = {};
		usb_log<descr_t::LOG_EP, descr_t::MAX_PACKET> log	 = {};
		volatile bool								  detach = false;

		void init()
		{
			mcu_f072::map_vectors_to_flash();

			dfu.on_detach	 = [](void* ctx) { ((per_f072_usb_log*)ctx)->detach = true; };
			dfu.callback_ctx = this;
			device.usb.dfu	 = &dfu;
			device.init();
		}

		void irq() { device.usb.irq(); }

		void poll()
		{
			if(detach)
			{
				mcu_f072::tim2_t::delay_ms(DETACH_MS);
				mcu_f072::dfu_reboot();
			}

			if constexpr(LAC_USE_LOG)
			{
				log.poll(device.usb, ::_SEGGER_RTT);
			}
		}
	};
} // namespace lac

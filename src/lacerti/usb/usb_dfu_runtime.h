/* Copyright (C) Noise Engineering
 * SPDX-License-Identifier: MIT
 */

#pragma once

#include "usb_setup.h"
#include <stdint.h>

namespace lac
{
	struct usb_dfu_runtime
	{
		static constexpr uint8_t ST_APP_IDLE   = 0;
		static constexpr uint8_t ST_APP_DETACH = 1;

		static constexpr uint8_t REQ_DETACH	   = 0x00;
		static constexpr uint8_t REQ_GETSTATUS = 0x03;
		static constexpr uint8_t REQ_GETSTATE  = 0x05;

		uint8_t dfu_iface = 0;

		void* callback_ctx			 = nullptr;
		void (*on_detach)(void* ctx) = nullptr;

		uint8_t state = ST_APP_IDLE;

		uint8_t status_response[6] = {};

		constexpr void cancel_data() {}

		template <typename usb_t>
		void on_setup(usb_t* usb, const usb_setup* s)
		{
			switch(s->request)
			{
				case REQ_DETACH:
					state = ST_APP_DETACH;
					usb->setup_ack();
					if(on_detach)
					{
						on_detach(callback_ctx);
					}
					break;
				case REQ_GETSTATUS:
					status_response[4] = state;
					usb->send(0, sizeof(status_response), status_response, "dfu getstatus");
					break;
				case REQ_GETSTATE: usb->send(0, 1, &state, "dfu getstate"); break;
				default: usb->per.stall_ep0(); break;
			}
		}

		template <typename usb_t>
		void on_recv(usb_t*, uint32_t, uint32_t, const uint8_t*)
		{}
	};
} // namespace lac

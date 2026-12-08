/* Copyright (C) Noise Engineering
 * SPDX-License-Identifier: MIT
 */

#pragma once

#include <mcu/stm/f072/per_f072_usb_log.h>
#include <usb/usbd.h>
#include <usb/usbd_core.h>
#include <usb/usbd_midi_dfu_log.h>

namespace lac
{
	using usbd_ui_open = usbd_midi_dfu_runtime_log<usbd_device{
													   .bcdUSB		   = USBD_VER_2_1,
													   .bMaxPacketSize = 32,
													   .idVendor	   = 0x0483,
													   .idProduct	   = 0x4E55,
													   .bcdDevice	   = 0x0001,
												   },
												   32,
												   u"Univer Inter MIDI">;

	using ui_open_usb = per_f072_usb_log<usbd_ui_open, u"Univer Inter">;
} // namespace lac

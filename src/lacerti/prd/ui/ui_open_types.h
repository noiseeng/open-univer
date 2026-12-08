/* Copyright (C) Noise Engineering
 * SPDX-License-Identifier: MIT
 */

#pragma once

#include <cstdint>
#include <eventus/midi/midi_queue.h>
#include <numerus/color.h>

namespace lac
{
	struct ui_open_inp
	{
		static constexpr uint32_t CLK_HZ = 48000000;

		uint32_t clk		= 0;
		bool	 usb_active = false;
	};

	struct ui_open_out
	{
		static constexpr uint32_t DAC_COUNT = 8;

		uint16_t	   dac[DAC_COUNT] = {};
		numerus::color led;

		static constexpr uint16_t note_to_dac(uint32_t note)
		{ return note * 1024u > 0xFFFFu ? uint16_t{0xFFFF} : static_cast<uint16_t>(note * 1024u); }
	};

	struct ui_open_port
	{
		::midi::byte_queue<128> inp;
		::midi::byte_queue<256> out;
	};

	struct ui_open_ports
	{
		ui_open_port usb;
		ui_open_port midi;
		ui_open_port left;
		ui_open_port right;
	};
} // namespace lac

/* Copyright (C) Noise Engineering
 * SPDX-License-Identifier: MIT
 */

#pragma once

#include "ui_open_types.h"
#include <array>
#include <cstdint>
#include <eventus/midi/midi_lex.h>
#include <eventus/midi/midi_message.h>
#include <numerus/color.h>
#include <utl/bug.h>

namespace lac
{
	struct ui_open_save
	{
		static constexpr uint32_t MAGIC = 0x4F504E31;

		uint32_t magic = 0;

		constexpr bool is_valid() const { return magic == MAGIC; }
		constexpr void defaults() { magic = MAGIC; }
	};

	struct ui_open_example
	{
		using save_t = ui_open_save;

		static constexpr uint32_t OUT_PITCH = 0;
		static constexpr uint32_t OUT_GATE	= 1;
		static constexpr uint32_t OUT_VEL	= 2;
		static constexpr uint32_t OUT_MOD	= 3;
		static constexpr uint32_t CHANNEL	= 0;
		static constexpr uint32_t LOW_NOTE	= 36;
		static constexpr uint32_t MAX_HELD	= 8;
		static constexpr uint8_t  CC_MOD	= 1;

		save_t save;

		::midi::lex lex_usb;
		::midi::lex lex_midi;

		std::array<uint8_t, MAX_HELD> held		 = {};
		uint32_t					  held_count = 0;

		constexpr void note_off(uint8_t note)
		{
			uint32_t n = 0;

			for(uint32_t i = 0; i < held_count; i++)
			{
				if(held[i] != note)
				{
					held[n++] = held[i];
				}
			}

			held_count = n;
		}

		constexpr void note_on(uint8_t note)
		{
			note_off(note);

			if(held_count == MAX_HELD)
			{
				note_off(held[0]);
			}

			held[held_count++] = note;
		}

		constexpr void message(const ::midi::message& m, ui_open_out& out)
		{
			if(m.get_status() >= ::midi::message::SYSTEM || (uint32_t)m.get_channel() != CHANNEL)
			{
				return;
			}

			if(m.is_note_on())
			{
				note_on(m.get_data1());
				out.dac[OUT_VEL] = m.get_data2_u16();
				bug_print("note on %d\n", (int)m.get_data1());
			}
			else if(m.is_note_off())
			{
				note_off(m.get_data1());
			}
			else if(m.is_cc() && m.get_data1() == CC_MOD)
			{
				out.dac[OUT_MOD] = m.get_data2_u16();
			}

			if(held_count > 0)
			{
				const uint32_t note = held[held_count - 1];
				out.dac[OUT_PITCH]	= ui_open_out::note_to_dac(note > LOW_NOTE ? note - LOW_NOTE : 0);
			}

			out.dac[OUT_GATE] = held_count > 0 ? 0xFFFF : 0;
		}

		constexpr void read(::midi::lex& lex, ui_open_port& port, ui_open_out& out)
		{
			port.inp.pop([&](uint8_t b) { lex(b, [&](const ::midi::message& m) { message(m, out); }, [](uint8_t) {}); });
		}

		constexpr void init(const ui_open_inp& in, ui_open_out& out, ui_open_ports& ports) { step(in, out, ports); }

		constexpr void step(const ui_open_inp& in, ui_open_out& out, ui_open_ports& ports)
		{
			read(lex_usb, ports.usb, out);
			read(lex_midi, ports.midi, out);
			ports.left.inp.pop([](uint8_t) {});
			ports.right.inp.pop([](uint8_t) {});

			out.led = held_count > 0  ? numerus::color::white()
					  : in.usb_active ? numerus::color::green()
									  : numerus::color::red();
		}
	};
} // namespace lac

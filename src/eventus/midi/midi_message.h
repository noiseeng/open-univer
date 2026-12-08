/* Copyright (C) Noise Engineering
 * SPDX-License-Identifier: MIT
 */

#pragma once

#include <cstddef>
#include <cstdint>
#include <bug/eabi.h>
#include "midi_enum.h"

namespace midi
{
	struct message
	{
		constexpr static uint8_t STATUS		 = 0x80;
		constexpr static uint8_t REAL_TIME	 = 0x08;
		constexpr static uint8_t RT_MASK	 = 0xF8;
		constexpr static uint8_t SYSEX_START = 0xf0;
		constexpr static uint8_t SYSEX_END	 = 0xf7;
		constexpr static uint8_t NOTE_OFF	 = 0x80;
		constexpr static uint8_t NOTE_ON	 = 0x90;
		constexpr static uint8_t POLY_TOUCH	 = 0xA0;
		constexpr static uint8_t CONTROL	 = 0xB0;
		constexpr static uint8_t PROGRAM	 = 0xC0;
		constexpr static uint8_t CHAN_TOUCH	 = 0xD0;
		constexpr static uint8_t BEND		 = 0xE0;
		constexpr static uint8_t SYSTEM		 = 0xF0;
		constexpr static uint8_t TIMING_CLK	 = 0xF8;
		constexpr static uint8_t START		 = 0xFA;
		constexpr static uint8_t RESUME		 = 0xFB;
		constexpr static uint8_t STOP		 = 0xFC;
		constexpr static uint8_t SENSE		 = 0xFE;
		constexpr static uint8_t MIDI_RESET	 = 0xFF;
		constexpr static uint8_t CHAN_MASK	 = 0x0F;
		constexpr static uint8_t CMD_MASK	 = 0xF0;

		constexpr static uint32_t MAX_INLINE = 4;

		uint8_t text[MAX_INLINE] = {0, 0, 0, 0};

		constexpr size_t size() const { return get_command_size(get_status()); }

		constexpr const uint8_t* data() const { return text; }

		uint8_t operator[](uint32_t idx) const
		{
			bug_assert(idx < size());
			return text[idx];
		}

		bool operator==(const midi::message& m) const
		{
			size_t a = size();
			size_t b = m.size();

			if(a == b)
			{
				for(size_t i = 0; i < a; i++)
				{
					if(text[i] != m.text[i])
					{
						return false;
					}
				}

				return true;
			}
			else
			{
				return false;
			}
		}

		constexpr static message from_data(size_t s, const uint8_t* data)
		{
			bug_assert(s <= 3);
			message m;

			for(size_t i = 0; i < s; i++)
			{
				m.text[i] = data[i];
			}

			return m;
		}

		constexpr static message pc(channel chan, program program)
		{ return message{{(uint8_t)(PROGRAM | chan), program}}; }

		constexpr static message cc(channel chan, controller ctl, value val)
		{ return message{{(uint8_t)(CONTROL | chan), ctl, val}}; }

		constexpr static message note_on(channel chan, note key, velocity vel)
		{ return message{{(uint8_t)(NOTE_ON | chan), key, vel}}; }

		constexpr static message note_off(channel chan, note key, velocity vel)
		{ return message{{(uint8_t)(NOTE_OFF | chan), key, vel}}; }

		constexpr static message bend(channel chan, int16_t s16)
		{
			const uint32_t u14 = (s16 + 0x8000) >> 2;

			return message{{
				(uint8_t)(BEND | chan),
				(uint8_t)(u14 & 0x7F),
				(uint8_t)((u14 >> 7) & 0x7F),
			}};
		}

		constexpr static message clock() { return message{{TIMING_CLK}}; }

		constexpr static message start() { return message{{START}}; }

		constexpr static message resume() { return message{{RESUME}}; }

		constexpr static message stop() { return message{{STOP}}; }

		constexpr static bool is_status(uint8_t b) { return 0 != (STATUS & b); }

		constexpr static bool is_realtime(uint8_t b) { return (b & RT_MASK) == RT_MASK; }

		constexpr bool is_valid() const { return is_status(get_status()); }

		constexpr bool is_note_on() const { return get_command() == NOTE_ON && get_data2() != 0; }

		constexpr bool is_note_off() const
		{ return get_command() == NOTE_OFF || (get_command() == NOTE_ON && get_data2() == 0); }

		constexpr bool is_note_off_status() const { return get_command() == NOTE_OFF; }

		constexpr bool is_note_on_status() const { return get_command() == NOTE_ON; }

		constexpr bool is_note() const { return is_note_on_status() || is_note_off_status(); }

		constexpr bool is_sysex() const { return get_status() == message::SYSEX_START; }

		constexpr bool is_cc() const { return get_command() == CONTROL; }

		constexpr bool is_bend() const { return get_command() == BEND; }

		constexpr bool is_chan_after() const { return get_command() == CHAN_TOUCH; }

		constexpr bool is_poly_after() const { return get_command() == POLY_TOUCH; }

		constexpr bool is_timing_clock() const { return get_status() == TIMING_CLK; }

		constexpr bool is_start() const { return get_status() == START; }

		constexpr bool is_resume() const { return get_status() == RESUME; }

		constexpr bool is_stop() const { return get_status() == STOP; }

		constexpr bool has_status() const { return is_status(get_status()); }

		constexpr bool is_sense() const { return get_status() == SENSE; }

		constexpr uint32_t get_command() const { return get_status() & CMD_MASK; }

		constexpr uint32_t get_command_shift() const { return get_command() >> 4; }

		constexpr uint8_t get_status() const { return text[0]; }

		constexpr uint8_t get_data1() const { return size() >= 2 ? text[1] : 0; }

		constexpr uint8_t get_data2() const { return size() >= 3 ? text[2] : 0; }

		constexpr uint8_t get_data1_u8() const { return get_data1() << 1; }

		constexpr uint8_t get_data2_u8() const { return get_data2() << 1; }

		constexpr uint16_t get_data1_u16() const { return get_data1() << 9; }

		constexpr uint16_t get_data2_u16() const { return get_data2() << 9; }

		constexpr int32_t get_bend_u14() const { return (text[2] << 7) | (text[1]); }

		constexpr int32_t get_bend_u16() const { return get_bend_u14() << 2; }

		constexpr int32_t get_bend_s16() const { return get_bend_u16() - 0x8000; }

		constexpr float get_data1_float() const { return midi_to_float(get_data1()); }

		constexpr float get_data2_float() const { return midi_to_float(get_data2()); }

		constexpr channel get_channel() const { return (channel)(get_status() & CHAN_MASK); }

		constexpr note get_note() const { return (note)get_data1(); }

		constexpr velocity get_velocity() const { return (velocity)get_data2(); }

		constexpr controller get_controller() const { return (controller)get_data1(); }

		constexpr program get_program() const { return (program)get_data1(); }

		constexpr value get_value() const { return (value)get_data2(); }

		constexpr value get_value1() const { return (value)get_data1(); }

		constexpr uint32_t get_spp() const
		{
			int h = ((int)text[2]) << 7;
			int l = ((int)text[1]);
			return h + l;
		}

		constexpr static uint8_t channel_size[7] = {3, 3, 3, 3, 2, 2, 3};
		constexpr static uint8_t common_size[8]	 = {0, 1, 3, 2, 1, 1, 1, 1};

		constexpr static uint32_t get_command_size(uint32_t status)
		{
			if((status & STATUS) == 0)
			{
				return 0;
			}

			const uint32_t command = (status >> 4) & 7;

			if(command == 7)
			{
				return (status & REAL_TIME) ? 1 : common_size[status & 0x07];
			}
			else
			{
				return channel_size[command];
			}
		}

		constexpr static uint32_t DEVICE_ANY = 0x7F;

		constexpr bool is_complete() const { return has_status(); }

		constexpr bool is_empty() const { return !has_status(); }

		constexpr bool is_program() const { return get_command() == PROGRAM; }

		constexpr void reset() { text[0] = 0; }

		constexpr void set_status(uint8_t s) { text[0] = s; }

		constexpr void set_running_status() {}

		constexpr int get_offset() const { return sizeof(*this); }

		template <class cb_t>
		constexpr void get_bytes(cb_t cb) const
		{
			bug_assert(is_complete());

			for(uint32_t i = 0; i < size(); i++)
			{
				cb(text[i]);
			}
		}

		void print() const { bug::print("mm %02x %02x %02x", text[0], text[1], text[2]); }
	};

	static_assert(sizeof(message) == 4, "midi_message size changed");

} // namespace midi
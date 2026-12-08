/* Copyright (C) Noise Engineering
 * SPDX-License-Identifier: MIT
 */

#pragma once

#include <cstddef>
#include <cstdint>
#include <bug/eabi.h>
#include "midi_lex.h"
#include "midi_message.h"

namespace midi
{
	constexpr inline uint8_t usb1_code(uint8_t status)
	{
		const uint8_t cmd = status >> 4;

		if(cmd == 0xF)
		{
			uint32_t s = message::get_command_size(status);
			return (uint8_t)(s == 1 ? 5 : s); //wtfusbmidi
		}
		else
		{
			return cmd;
		}
	}

	struct usb1_sysex_enc
	{
		uint32_t i		= 0;
		uint8_t	 msg[3] = {0, 0, 0};

		constexpr void reset() { i = 0; }

		template <class cb_t>
		constexpr void push(uint32_t count, const uint8_t* data, cb_t cb)
		{
			bug_assert(data[count - 1] == message::SYSEX_END);

			const uint8_t* end = data + count;

			while(data < end)
			{
				push(*data++, [&](uint8_t b) { cb(b); });
			}

			finish([&](uint8_t b) { cb(b); });
		}

		template <class cb_t>
		constexpr void push(uint8_t b, cb_t cb)
		{
			msg[i] = b;

			i = (i + 1) % 3;

			if(i == 0)
			{
				cb(msg[2] == message::SYSEX_END ? 7 : 4);
				cb(msg[0]);
				cb(msg[1]);
				cb(msg[2]);
			}
		}

		constexpr size_t push(uint8_t b, uint8_t out[4])
		{
			msg[i] = b;

			i = (i + 1) % 3;

			if(i == 0)
			{
				out[0] = (msg[2] == message::SYSEX_END ? 7 : 4);
				out[1] = msg[0];
				out[2] = msg[1];
				out[3] = msg[2];
				return 4;
			}

			return 0;
		}

		template <class cb_t>
		constexpr void finish(cb_t cb)
		{
			switch(i % 3) // NOLINT(bugprone-switch-missing-default-case)
			{
				case 0: break;
				case 1:
					bug_assert(msg[0] == message::SYSEX_END);
					cb(5);
					cb(msg[0]);
					cb(0);
					cb(0);
					break;
				case 2:
					bug_assert(msg[1] == message::SYSEX_END);
					cb(6);
					cb(msg[0]);
					cb(msg[1]);
					cb(0);
					break;
			}
		}

		constexpr size_t finish(uint8_t out[4])
		{
			switch(i % 3)
			{
				default: bug_assert(false); //fall thru
				case 0: return 0;
				case 1:
					bug_assert(msg[0] == message::SYSEX_END);
					out[0] = 5;
					out[1] = msg[0];
					out[2] = 0;
					out[3] = 0;
					return 4;
				case 2:
					bug_assert(msg[1] == message::SYSEX_END);
					out[0] = 6;
					out[1] = msg[0];
					out[2] = msg[1];
					out[3] = 0;
					return 4;
			}
		}
	};

	constexpr inline void usb1_enc(const uint8_t mm[3], uint8_t data[4])
	{
		data[0] = usb1_code(mm[0]);
		data[1] = mm[0];
		data[2] = mm[1];
		data[3] = mm[2];
	}

	constexpr inline void usb1_enc(const message& mm, uint8_t data[4])
	{ usb1_enc(mm.text, data); }

	template <class cb_t>
	constexpr void usb1_enc(uint32_t count, const uint8_t* data, cb_t cb)
	{
		bug_assert(data[count - 1] == message::SYSEX_END);

		usb1_sysex_enc enc;

		enc.push(count, data, [&](uint8_t b) { cb(b); });
	}

	constexpr static uint8_t TYPE_SIZE[16] = {0, 0, 2, 3, 3, 1, 2, 3, 3, 3, 3, 3, 2, 2, 3, 1};

	template <class cbm_t, class cbs_t>
	constexpr inline void usb1_lex(lex& lex, int count, const uint8_t* data, cbm_t cbm, cbs_t cbs)
	{
		const uint8_t* end = data + count;

		while(data < end)
		{
			const uint8_t head = *data;
			const uint8_t size = TYPE_SIZE[head & 0x0F];

			bug_assert(data + size <= end);

			lex(size, data + 1, cbm, cbs);

			data += 4;
		}
	}

	template <class inpq_t>
	constexpr inline uint32_t usb1_push(uint32_t count, const uint8_t* data, inpq_t& q)
	{
		const uint8_t* end = data + count;

		while(data < end)
		{
			const uint8_t head = *data;
			const size_t  size = TYPE_SIZE[head & 0x0F];

			bug_assert(data + size <= end);

			for(size_t i = 0; i < size; i++)
			{
				q.push(data[1 + i]);
			}

			data += 4;
		}

		return count;
	}

	struct midi_to_usb1
	{
		lex			   m;
		usb1_sysex_enc sysex;

		constexpr size_t operator()(uint8_t in, uint8_t out[4])
		{
			size_t amt = 0;

			m(
				in,
				[&](const message& mm) {
					usb1_enc(mm, out);
					amt += 4;
				},
				[&](uint8_t sb) {
					if(sb == message::SYSEX_START)
					{
						sysex.reset();
					}

					amt += sysex.push(sb, out);

					if(sb == message::SYSEX_END)
					{
						amt += sysex.finish(out);
					}
				});

			bug_assert(amt == 0 || amt == 4);

			return amt;
		}
	};

} // namespace midi
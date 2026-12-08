/* Copyright (C) Noise Engineering
 * SPDX-License-Identifier: MIT
 */

#pragma once

#include <cstddef>
#include <cstdint>
#include "midi_message.h"

namespace midi
{
	struct lex
	{
		uint8_t bytes[4] = {0, 0, 0, 0};

		size_t count = 0;

		constexpr void reset() { count = 0; }

		constexpr bool is_sysex() const { return count > 0 && bytes[0] == message::SYSEX_START; }

		template <class cbm_t, class cbs_t>
		constexpr void operator()(uint8_t data, cbm_t cbm, cbs_t cbs)
		{
			if(message::is_realtime(data))
			{
				cbm(message{{data}});
				return;
			}

			const bool is_status = message::is_status(data);

			if(is_sysex() && is_status && data != message::SYSEX_END)
			{
				reset(); //invalid sysex termination
				cbs(message::SYSEX_END);
			}

			if(is_sysex())
			{
				cbs(data);

				if(data == message::SYSEX_END)
				{
					reset();
				}
			}
			else
			{
				if(is_status)
				{
					bytes[0] = data;
					count	 = 1;

					if(is_sysex())
					{
						cbs(data);
					}
				}
				else if(count && count <= 2)
				{
					bytes[count++] = data;
				}

				if(count && message::get_command_size(bytes[0]) == count)
				{
					cbm(message{bytes[0], bytes[1], bytes[2]});
					count = 1; //setup for running status
				}
			}
		}

		template <class cbm_t, class cbs_t>
		constexpr void operator()(uint32_t count, const uint8_t* data, cbm_t cbm, cbs_t cbs)
		{
			for(uint32_t i = 0; i < count; i++)
			{
				(*this)(data[i], cbm, cbs);
			}
		}
	};
} // namespace midi
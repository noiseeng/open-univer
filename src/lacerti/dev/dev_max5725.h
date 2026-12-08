/* Copyright (C) Noise Engineering
 * SPDX-License-Identifier: MIT
 */

#pragma once

#include <cstring>
#include <stdint.h>
#include <utl/bug.h>

namespace lac
{
	template <typename spi_type>
	struct dev_max5725
	{
		enum dac_state
		{
			DAC_START0 = 0,
			DAC_START1 = 1,
			DAC_START2 = 2,
			DAC_START3 = 3,
			DAC_START4 = 4,
			DAC_START5 = 5,
			DAC_START6 = 6,
			DAC_START7 = 7,
			DAC_LATCH  = 8,
			DAC_IDLE   = 9
		};

		const static uint32_t CHANNEL_COUNT = 8;
		const static uint8_t  LOAD_COMMAND	= 0xC1;
		const static uint8_t  VALUE_COMMAND = 0b10000000;
		const static uint8_t  SET_COMMAND	= 0b10110000;

		const static uint32_t BUF_SIZE = 3;

		spi_type spi;

		uint8_t	 spi_buffer[BUF_SIZE]	   = {0, 0, 0};
		uint16_t data_cache[CHANNEL_COUNT] = {0, 0, 0, 0, 0, 0, 0, 0};
		bool	 send_flags[CHANNEL_COUNT] = {false, false, false, false, false, false, false, false};
		bool	 simul_latch			   = true;

		dac_state state = DAC_IDLE;

		dev_max5725() { clear(); }

		void blk_send(const uint16_t data[CHANNEL_COUNT], uint16_t prev_data[CHANNEL_COUNT], bool force)
		{
			bool need_latch = false;

			for(uint32_t i = 0; i < CHANNEL_COUNT; i++)
			{
				if(data[i] != prev_data[i] || force)
				{
					spi_buffer[0] = (uint8_t)(VALUE_COMMAND | i);
					spi_buffer[1] = (uint8_t)((data[i] >> 8) & 0xFF);
					spi_buffer[2] = (uint8_t)(data[i] & 0xFF);
					spi.blk_send(BUF_SIZE, spi_buffer);
					prev_data[i] = data[i];
					need_latch	 = true;
				}
				memset(spi_buffer, 0, BUF_SIZE);
			}

			if(need_latch)
			{
				spi_buffer[0] = LOAD_COMMAND;
				spi.blk_send(BUF_SIZE, spi_buffer);
			}
		}

		void blk_send(const uint16_t data[CHANNEL_COUNT]) { blk_send(data, data_cache, false); }

		static dac_state& next(dac_state& s) { return s = (dac_state)(((int)s) + 1); }

		void state_latch(bool latch = false)
		{
			if(!simul_latch)
			{
				spi_buffer[0] = LOAD_COMMAND;
				spi_buffer[1] = spi_buffer[2] = 0;
				spi.pol_send(BUF_SIZE, spi_buffer);
			}
			next(state);
		}

		void state_data()
		{
			if(send_flags[state])
			{
				const uint8_t cmd = simul_latch ? SET_COMMAND : VALUE_COMMAND;

				spi_buffer[0] = state | cmd;
				spi_buffer[1] = (uint8_t)((data_cache[state] >> 8) & 0xFF);
				spi_buffer[2] = (uint8_t)((data_cache[state] >> 0) & 0xFF);

				spi.pol_send(BUF_SIZE, spi_buffer);
			}
			next(state);
		}
		uint32_t c = 0;

		bool pol_check()
		{
			c += 1;
			auto prev = state;

			for(;;)
			{
				if(spi.pol_check())
				{
					switch(state)
					{
						case DAC_START0:
						case DAC_START1:
						case DAC_START2:
						case DAC_START3:
						case DAC_START4:
						case DAC_START5:
						case DAC_START6:
						case DAC_START7: state_data(); break;
						case DAC_LATCH: state_latch(); break;
						case DAC_IDLE: return true;
						default: lac_assert(false); break;
					}
				}

				if(prev == state)
				{
					break;
				}
			}

			return false;
		}

		void pol_send(bool simul_latch, const uint16_t data[CHANNEL_COUNT])
		{
			lac_assert(pol_check());

			this->simul_latch = simul_latch;

			bool start = false;

			for(uint32_t i = 0; i < CHANNEL_COUNT; i++)
			{
				send_flags[i] = data_cache[i] != data[i];
				data_cache[i] = data[i];
				start |= send_flags[i];
			}

			if(start)
			{
				state = DAC_START0;
				pol_check();
			}
		}

		void clear()
		{
			uint16_t data[CHANNEL_COUNT];

			for(uint32_t i = 0; i < CHANNEL_COUNT; i++)
			{
				data_cache[i] = 1;
				data[i]		  = 0;
			}

			blk_send(data);
		}

		void vegas_step()
		{
			uint16_t data[CHANNEL_COUNT];

			for(uint32_t i = 0; i < CHANNEL_COUNT; i++)
			{
				data[i] = data_cache[i] + ((i + 1) << 2);
			}

			blk_send(data);
		}
	};

} // namespace lac
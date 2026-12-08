/* Copyright (C) Noise Engineering
 * SPDX-License-Identifier: MIT
 */

#pragma once

#include <cstddef>
#include <cstdint>
#include <atomic>
#include <bug/eabi.h>
#include "midi_message.h"

namespace midi
{
	template <size_t qcount, typename value_t>
	struct queue
	{
		static_assert((qcount & (qcount - 1)) == 0);

		const static uint32_t COUNT = qcount;
		const static uint32_t MASK	= COUNT - 1;

		value_t				  events[COUNT];
		std::atomic<uint32_t> event_head = 0;
		std::atomic<uint32_t> event_tail = 0;

		static constexpr uint32_t advance(size_t x, uint32_t n) { return (x + n) & MASK; }

		static constexpr uint32_t next(size_t x) { return advance(x, 1); }

		constexpr void reset()
		{
			event_head.store(0, std::memory_order_release);
			event_tail.store(0, std::memory_order_release);
		}

		constexpr uint32_t get_available() const { return COUNT - size() - 1; }

		constexpr bool is_ready(uint32_t count = 1) const { return get_available() >= count; }

		constexpr bool is_full() const
		{
			return next(event_head.load(std::memory_order_relaxed))
				   == event_tail.load(std::memory_order_acquire);
		}

		constexpr bool is_empty() const { return size() == 0; }

		constexpr bool wraps() const
		{
			return event_head.load(std::memory_order_relaxed)
				   < event_tail.load(std::memory_order_relaxed);
		}

		constexpr uint32_t size() const
		{
			const uint32_t h = event_head.load(std::memory_order_relaxed);
			const uint32_t t = event_tail.load(std::memory_order_relaxed);
			return h < t ? COUNT - (t - h) : h - t;
		}

		constexpr void push(value_t e)
		{
			const uint32_t head		 = event_head.load(std::memory_order_relaxed);
			const uint32_t next_head = next(head);

			if(next_head != event_tail.load(std::memory_order_acquire))
			{
				events[head] = e;
				event_head.store(next_head, std::memory_order_release);
			}
			else
			{
				bug_assert(!is_full());
			}
		}

		constexpr bool peek(value_t& e)
		{
			std::atomic_thread_fence(std::memory_order_acquire);

			if(event_head.load(std::memory_order_relaxed)
			   != event_tail.load(std::memory_order_relaxed))
			{
				e = events[event_tail.load(std::memory_order_relaxed)];

				return true;
			}

			return false;
		}

		constexpr value_t* peek()
		{
			const uint32_t tail = event_tail.load(std::memory_order_relaxed);

			if(event_head.load(std::memory_order_acquire) != tail)
			{
				return events + tail;
			}

			return nullptr;
		}

		constexpr bool pop(value_t& e)
		{
			if(event_head.load(std::memory_order_acquire)
			   != event_tail.load(std::memory_order_relaxed))
			{
				e = events[event_tail.load(std::memory_order_relaxed)];

				event_tail.store(next(event_tail.load(std::memory_order_relaxed)),
								 std::memory_order_release);

				return true;
			}

			return false;
		}

		constexpr value_t pop()
		{
			if(event_head.load(std::memory_order_acquire)
			   != event_tail.load(std::memory_order_relaxed))
			{
				const uint32_t tail = event_tail.load(std::memory_order_relaxed);
				value_t		   v	= events[tail];

				event_tail.store(next(tail), std::memory_order_release);

				return v;
			}

			return {};
		}

		template <class read_t>
		constexpr void pop(read_t&& write)
		{
			while(size())
			{
				write(pop());
			}
		}

		template <class ready_t, class read_t>
		constexpr void pop(ready_t ready, read_t read)
		{
			while(ready() && size())
			{
				read(pop());
			}
		}

		template <class cbr_t, class cbd_t>
		constexpr void push(cbr_t rdy, cbd_t data)
		{
			while(is_ready() && rdy())
			{
				push(data());
			}
		}

		constexpr void push(uint32_t count, const uint8_t* data)
		{
			bug_assert(is_ready(count));

			const uint8_t* end = data + count;

			while(data < end)
			{
				push(*data++);
			}
		}
	};

	template <size_t count>
	using byte_queue = queue<count, uint8_t>;

	template <size_t count>
	using message_queue = queue<count, message>;
} // namespace midi
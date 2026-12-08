/* Copyright (C) Noise Engineering
 * SPDX-License-Identifier: MIT
 */

#pragma once

#include <cstdint>
#include <new>

namespace lac
{
	template <typename type_t>
	struct delay_init
	{
		alignas(4) uint8_t bytes[sizeof(type_t)];

		type_t* for_debugger = 0;

		type_t* ptr() { return (type_t*)bytes; }

		type_t* operator->() { return ptr(); }

		void init()
		{
			for_debugger = (type_t*)bytes;
			new(this->ptr()) type_t();
		}
	};
} // namespace lac

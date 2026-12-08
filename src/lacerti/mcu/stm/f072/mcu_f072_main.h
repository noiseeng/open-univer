/* Copyright (C) Noise Engineering
 * SPDX-License-Identifier: MIT
 */

#pragma once

#include <utl/delay_init.h>

namespace lac
{
	template <typename brd_t>
	delay_init<brd_t> f072_board;

	template <typename brd_t, typename... arg_t>
	int f072_main(arg_t... args)
	{
		f072_board<brd_t>.init();
		f072_board<brd_t>->main(args...);

		return 0;
	}
} // namespace lac

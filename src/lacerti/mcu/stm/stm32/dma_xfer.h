/* Copyright (C) Noise Engineering
 * SPDX-License-Identifier: MIT
 */

#pragma once
#include <concepts>
#include <cstdint>

namespace lac
{
	template <typename dma_t>
	concept dma_xfer = requires(volatile uint32_t *per, uint8_t *mem, uint32_t len) {
		dma_t::init(false);
		dma_t::start(per, mem, len);
		{ dma_t::get_remain() } -> std::convertible_to<uint32_t>;
	};
} // namespace lac

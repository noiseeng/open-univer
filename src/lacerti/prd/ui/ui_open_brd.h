/* Copyright (C) Noise Engineering
 * SPDX-License-Identifier: MIT
 */

#pragma once

#include <array>
#include <cstdint>
#include <cstring>

#include <dev/dev_led_rgb.h>
#include <dev/dev_led_rgb_pwm.h>
#include <dev/dev_max5725.h>
#include <eventus/midi/midi_enum.h>
#include <eventus/midi/midi_usb1.h>
#include <mcu/stm/f0/per_f0_flash_sequence.h>
#include <mcu/stm/f0/per_f0_spi.h>
#include <mcu/stm/f0/per_f0_usart.h>
#include <mcu/stm/f0/reg_f0_flash.h>
#include <mcu/stm/f072/adr_f072.h>
#include <mcu/stm/f072/mcu_f072.h>
#include <mcu/stm/f072/STM32F072C8Ux.pin.h>
#include <mcu/stm/stm32/per_gpio.h>

#include "ui_open_types.h"
#include "ui_open_usb.h"

namespace lac
{
	template <typename app_t>
	struct ui_open_brd : mcu_f072
	{
		using pin_t = pin_stm32f072c8ux;

		static_assert(ui_open_inp::CLK_HZ == tim2_t::get_hz());

		static constexpr uint32_t FLASH_SAVE_SIZE = 2 * 2048;

		alignas(reg_f0_flash::PAGE_ALIGN) static inline const uint8_t FLASH_SAVE[FLASH_SAVE_SIZE] = {};
		static constexpr uint32_t EXPAND_HZ														  = 1000000;
		static constexpr uint32_t SAVE_SETTLE_MS												  = 2000;
		static constexpr uint32_t USB_PACKET													  = usbd_ui_open::MAX_PACKET;
		static constexpr uint32_t MIDI_EP														  = usbd_ui_open::MIDI_EP;

		static constexpr std::array<uint8_t, ui_open_out::DAC_COUNT> DAC_CHANNEL = {7, 5, 6, 4, 0, 3, 1, 2};

		using right_tx_t  = pin_t::usart4_tx_a0;
		using right_rx_t  = pin_t::usart4_rx_a1;
		using left_tx_t	  = pin_t::usart2_tx_a2;
		using left_rx_t	  = pin_t::usart2_rx_a3;
		using gpo_led1b_t = pin_t::gpo_a5;
		using midi_tx_t	  = pin_t::usart1_tx_a9;
		using midi_rx_t	  = pin_t::usart1_rx_a10;
		using dac_nss_t	  = pin_t::gpio_a15;
		using gpo_led1g_t = pin_t::gpo_b0;
		using gpo_led1r_t = pin_t::gpo_b2;
		using dac_sck_t	  = pin_t::spi1_sck_b3;
		using dac_mosi_t  = pin_t::spi1_mosi_b5;

		using led_t		   = dev_led_rgb<gpo_led1r_t, gpo_led1g_t, gpo_led1b_t, 1>;
		using rgb_t		   = dev_led_rgb_pwm<led_t, 8>;
		using uart_left_t  = per_f0_usart<mcu_f072, adr_f072::USART2, left_tx_t, left_rx_t, tim2_t>;
		using uart_right_t = per_f0_usart<mcu_f072, adr_f072::USART4, right_tx_t, right_rx_t, tim2_t>;
		using uart_midi_t  = per_f0_usart<mcu_f072, adr_f072::USART1, midi_tx_t, midi_rx_t, tim2_t>;
		using spi1_t	   = per_f0_spi<mcu_f072, adr_f072::SPI1, dac_mosi_t, gpio_null, dac_sck_t, dac_nss_t>;
		using dac_t		   = dev_max5725<spi1_t>;
		using flash_save_t = per_f0_flash_sequence<tim2_t, flash_t, typename app_t::save_t, FLASH_SAVE_SIZE>;

		rgb_t				   rgb;
		dac_t				   dac;
		ui_open_usb			   usb;
		ui_open_inp			   in;
		ui_open_out			   out;
		ui_open_ports		   ports;
		uart_left_t			   uart_left  = {EXPAND_HZ, false, true, false, false, true};
		uart_right_t		   uart_right = {EXPAND_HZ, false, true, false, false, true};
		uart_midi_t			   uart_midi  = {::midi::MIDI_HZ, false, false, false, false, true};
		app_t				   app;
		flash_save_t		   flash_save;
		typename app_t::save_t save_tmp;

		::midi::midi_to_usb1 usb_enc;
		uint32_t			 usb_tx_size = 0;

		alignas(4) std::array<uint8_t, USB_PACKET> usb_tx = {};

		ui_open_brd() { rgb.led.set_white(); }

		template <typename uart_t>
		static void irq_port(uart_t& uart, ui_open_port& port)
		{
			uart.irq(
				[&](uint8_t b) {
					if(port.inp.is_ready())
					{
						port.inp.push(b);
					}
				},
				[&]() { return !port.out.is_empty(); },
				[&]() { return port.out.pop(); });
		}

		void irq_usart1() { irq_port(uart_midi, ports.midi); }
		void irq_usart2() { irq_port(uart_left, ports.left); }
		void irq_usart3_8() { irq_port(uart_right, ports.right); }
		void irq_usb() { usb.irq(); }

		template <typename uart_t>
		static void poll_port(uart_t& uart, ui_open_port& port)
		{
			if(!port.out.is_empty())
			{
				uart.set_irq_txe(true);
			}
		}

		void step_usb_rx()
		{
			auto& dev = usb.device.usb;

			const uint32_t count = dev.get_data_count(MIDI_EP) & ~3u;

			if(count > 0 && ports.usb.inp.is_ready(count))
			{
				::midi::usb1_push(count, dev.get_data(MIDI_EP), ports.usb.inp);
				dev.set_ep_ready(MIDI_EP);
			}
		}

		void step_usb_tx()
		{
			auto& dev = usb.device.usb;

			if(!dev.is_send_idle(MIDI_EP))
			{
				return;
			}

			usb_tx_size = 0;

			while(usb_tx_size < USB_PACKET && !ports.usb.out.is_empty())
			{
				usb_tx_size += (uint32_t)usb_enc(ports.usb.out.pop(), usb_tx.data() + usb_tx_size);
			}

			if(usb_tx_size > 0)
			{
				dev.send(MIDI_EP, usb_tx_size, usb_tx.data(), "midi");
			}
		}

		void step_usb()
		{
			usb.poll();

			in.usb_active = usb.device.usb.is_active();

			if(in.usb_active)
			{
				step_usb_rx();
				step_usb_tx();
			}
			else
			{
				ports.usb.out.reset();
			}
		}

		void step_dac()
		{
			if(dac.pol_check())
			{
				std::array<uint16_t, ui_open_out::DAC_COUNT> values = {};

				for(uint32_t i = 0; i < ui_open_out::DAC_COUNT; i++)
				{
					values[DAC_CHANNEL[i]] = out.dac[i];
				}

				dac.pol_send(true, values.data());
			}
		}

		void main()
		{
			flash_save.init(FLASH_SAVE, app.save);

			usb.init();

			in.clk = tim2_t::get_clk();
			app.init(in, out, ports);

			for(;;)
			{
				in.clk = tim2_t::get_clk();

				step_usb();

				app.step(in, out, ports);

				poll_port(uart_midi, ports.midi);
				poll_port(uart_left, ports.left);
				poll_port(uart_right, ports.right);

				rgb = out.led;
				rgb();

				step_dac();

				flash_save.pol_save(&app.save, &save_tmp, tim2_t::ms_to_clk(SAVE_SETTLE_MS));
			}
		}
	};
} // namespace lac

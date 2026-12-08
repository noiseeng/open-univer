/* Copyright (C) Noise Engineering
 * SPDX-License-Identifier: MIT
 */

#pragma once

#include <mcu/stm/f072/adr_f072.h>
#include <mcu/stm/stm32/per_adc.h>
#include <mcu/stm/stm32/per_gpio.h>
#include <mcu/stm/stm32/reg_gpio.h>

namespace lac
{
	struct pin_stm32f072c8ux
	{
		using gpio_a0		= gpio_bit<adr_f072::GPIOA, 0>;
		using gpi_a0		= gpio_bit<adr_f072::GPIOA, 0, GPIO_NOT_ALT, GPIO_MODE_IN>;
		using gpipu_a0		= gpio_bit<adr_f072::GPIOA, 0, GPIO_NOT_ALT, GPIO_MODE_INPU>;
		using gpipd_a0		= gpio_bit<adr_f072::GPIOA, 0, GPIO_NOT_ALT, GPIO_MODE_INPD>;
		using gpo_a0		= gpio_bit<adr_f072::GPIOA, 0, GPIO_NOT_ALT, GPIO_MODE_OUT>;
		using adc_a0		= adc_pin<gpio_a0, 0>;
		using comp1_inm_a0	= gpio_bit<adr_f072::GPIOA, 0>;
		using comp1_out_a0	= gpio_bit<adr_f072::GPIOA, 0, 7>;
		using rtc_tamp2_a0	= gpio_bit<adr_f072::GPIOA, 0>;
		using sys_wkup1_a0	= gpio_bit<adr_f072::GPIOA, 0>;
		using tim2_ch1_a0	= gpio_bit<adr_f072::GPIOA, 0, 2>;
		using tim2_etr_a0	= gpio_bit<adr_f072::GPIOA, 0, 2>;
		using tsc_g1_io1_a0 = gpio_bit<adr_f072::GPIOA, 0, 3>;
		using usart2_cts_a0 = gpio_bit<adr_f072::GPIOA, 0, 1>;
		using usart4_tx_a0	= gpio_bit<adr_f072::GPIOA, 0, 4>;

		using gpio_a1		= gpio_bit<adr_f072::GPIOA, 1>;
		using gpi_a1		= gpio_bit<adr_f072::GPIOA, 1, GPIO_NOT_ALT, GPIO_MODE_IN>;
		using gpipu_a1		= gpio_bit<adr_f072::GPIOA, 1, GPIO_NOT_ALT, GPIO_MODE_INPU>;
		using gpipd_a1		= gpio_bit<adr_f072::GPIOA, 1, GPIO_NOT_ALT, GPIO_MODE_INPD>;
		using gpo_a1		= gpio_bit<adr_f072::GPIOA, 1, GPIO_NOT_ALT, GPIO_MODE_OUT>;
		using adc_a1		= adc_pin<gpio_a1, 1>;
		using comp1_inp_a1	= gpio_bit<adr_f072::GPIOA, 1>;
		using tim15_ch1n_a1 = gpio_bit<adr_f072::GPIOA, 1, 5>;
		using tim2_ch2_a1	= gpio_bit<adr_f072::GPIOA, 1, 2>;
		using tsc_g1_io2_a1 = gpio_bit<adr_f072::GPIOA, 1, 3>;
		using usart2_de_a1	= gpio_bit<adr_f072::GPIOA, 1, 1>;
		using usart2_rts_a1 = gpio_bit<adr_f072::GPIOA, 1, 1>;
		using usart4_rx_a1	= gpio_bit<adr_f072::GPIOA, 1, 4>;

		using gpio_a2		= gpio_bit<adr_f072::GPIOA, 2>;
		using gpi_a2		= gpio_bit<adr_f072::GPIOA, 2, GPIO_NOT_ALT, GPIO_MODE_IN>;
		using gpipu_a2		= gpio_bit<adr_f072::GPIOA, 2, GPIO_NOT_ALT, GPIO_MODE_INPU>;
		using gpipd_a2		= gpio_bit<adr_f072::GPIOA, 2, GPIO_NOT_ALT, GPIO_MODE_INPD>;
		using gpo_a2		= gpio_bit<adr_f072::GPIOA, 2, GPIO_NOT_ALT, GPIO_MODE_OUT>;
		using adc_a2		= adc_pin<gpio_a2, 2>;
		using comp2_inm_a2	= gpio_bit<adr_f072::GPIOA, 2>;
		using comp2_out_a2	= gpio_bit<adr_f072::GPIOA, 2, 7>;
		using sys_wkup4_a2	= gpio_bit<adr_f072::GPIOA, 2>;
		using tim15_ch1_a2	= gpio_bit<adr_f072::GPIOA, 2, 0>;
		using tim2_ch3_a2	= gpio_bit<adr_f072::GPIOA, 2, 2>;
		using tsc_g1_io3_a2 = gpio_bit<adr_f072::GPIOA, 2, 3>;
		using usart2_tx_a2	= gpio_bit<adr_f072::GPIOA, 2, 1>;

		using gpio_a3		= gpio_bit<adr_f072::GPIOA, 3>;
		using gpi_a3		= gpio_bit<adr_f072::GPIOA, 3, GPIO_NOT_ALT, GPIO_MODE_IN>;
		using gpipu_a3		= gpio_bit<adr_f072::GPIOA, 3, GPIO_NOT_ALT, GPIO_MODE_INPU>;
		using gpipd_a3		= gpio_bit<adr_f072::GPIOA, 3, GPIO_NOT_ALT, GPIO_MODE_INPD>;
		using gpo_a3		= gpio_bit<adr_f072::GPIOA, 3, GPIO_NOT_ALT, GPIO_MODE_OUT>;
		using adc_a3		= adc_pin<gpio_a3, 3>;
		using comp2_inp_a3	= gpio_bit<adr_f072::GPIOA, 3>;
		using tim15_ch2_a3	= gpio_bit<adr_f072::GPIOA, 3, 0>;
		using tim2_ch4_a3	= gpio_bit<adr_f072::GPIOA, 3, 2>;
		using tsc_g1_io4_a3 = gpio_bit<adr_f072::GPIOA, 3, 3>;
		using usart2_rx_a3	= gpio_bit<adr_f072::GPIOA, 3, 1>;

		using gpio_a4		= gpio_bit<adr_f072::GPIOA, 4>;
		using gpi_a4		= gpio_bit<adr_f072::GPIOA, 4, GPIO_NOT_ALT, GPIO_MODE_IN>;
		using gpipu_a4		= gpio_bit<adr_f072::GPIOA, 4, GPIO_NOT_ALT, GPIO_MODE_INPU>;
		using gpipd_a4		= gpio_bit<adr_f072::GPIOA, 4, GPIO_NOT_ALT, GPIO_MODE_INPD>;
		using gpo_a4		= gpio_bit<adr_f072::GPIOA, 4, GPIO_NOT_ALT, GPIO_MODE_OUT>;
		using adc_a4		= adc_pin<gpio_a4, 4>;
		using comp1_inm_a4	= gpio_bit<adr_f072::GPIOA, 4>;
		using comp2_inm_a4	= gpio_bit<adr_f072::GPIOA, 4>;
		using dac_out1_a4	= gpio_bit<adr_f072::GPIOA, 4>;
		using i2s1_ws_a4	= gpio_bit<adr_f072::GPIOA, 4, 0>;
		using spi1_nss_a4	= gpio_bit<adr_f072::GPIOA, 4, 0>;
		using tim14_ch1_a4	= gpio_bit<adr_f072::GPIOA, 4, 4>;
		using tsc_g2_io1_a4 = gpio_bit<adr_f072::GPIOA, 4, 3>;
		using usart2_ck_a4	= gpio_bit<adr_f072::GPIOA, 4, 1>;

		using gpio_a5		= gpio_bit<adr_f072::GPIOA, 5>;
		using gpi_a5		= gpio_bit<adr_f072::GPIOA, 5, GPIO_NOT_ALT, GPIO_MODE_IN>;
		using gpipu_a5		= gpio_bit<adr_f072::GPIOA, 5, GPIO_NOT_ALT, GPIO_MODE_INPU>;
		using gpipd_a5		= gpio_bit<adr_f072::GPIOA, 5, GPIO_NOT_ALT, GPIO_MODE_INPD>;
		using gpo_a5		= gpio_bit<adr_f072::GPIOA, 5, GPIO_NOT_ALT, GPIO_MODE_OUT>;
		using adc_a5		= adc_pin<gpio_a5, 5>;
		using cec_a5		= gpio_bit<adr_f072::GPIOA, 5, 1>;
		using comp1_inm_a5	= gpio_bit<adr_f072::GPIOA, 5>;
		using comp2_inm_a5	= gpio_bit<adr_f072::GPIOA, 5>;
		using dac_out2_a5	= gpio_bit<adr_f072::GPIOA, 5>;
		using i2s1_ck_a5	= gpio_bit<adr_f072::GPIOA, 5, 0>;
		using spi1_sck_a5	= gpio_bit<adr_f072::GPIOA, 5, 0>;
		using tim2_ch1_a5	= gpio_bit<adr_f072::GPIOA, 5, 2>;
		using tim2_etr_a5	= gpio_bit<adr_f072::GPIOA, 5, 2>;
		using tsc_g2_io2_a5 = gpio_bit<adr_f072::GPIOA, 5, 3>;

		using gpio_a6		= gpio_bit<adr_f072::GPIOA, 6>;
		using gpi_a6		= gpio_bit<adr_f072::GPIOA, 6, GPIO_NOT_ALT, GPIO_MODE_IN>;
		using gpipu_a6		= gpio_bit<adr_f072::GPIOA, 6, GPIO_NOT_ALT, GPIO_MODE_INPU>;
		using gpipd_a6		= gpio_bit<adr_f072::GPIOA, 6, GPIO_NOT_ALT, GPIO_MODE_INPD>;
		using gpo_a6		= gpio_bit<adr_f072::GPIOA, 6, GPIO_NOT_ALT, GPIO_MODE_OUT>;
		using adc_a6		= adc_pin<gpio_a6, 6>;
		using comp1_out_a6	= gpio_bit<adr_f072::GPIOA, 6, 7>;
		using i2s1_mck_a6	= gpio_bit<adr_f072::GPIOA, 6, 0>;
		using spi1_miso_a6	= gpio_bit<adr_f072::GPIOA, 6, 0>;
		using tim16_ch1_a6	= gpio_bit<adr_f072::GPIOA, 6, 5>;
		using tim1_bkin_a6	= gpio_bit<adr_f072::GPIOA, 6, 2>;
		using tim3_ch1_a6	= gpio_bit<adr_f072::GPIOA, 6, 1>;
		using tsc_g2_io3_a6 = gpio_bit<adr_f072::GPIOA, 6, 3>;
		using usart3_cts_a6 = gpio_bit<adr_f072::GPIOA, 6, 4>;

		using gpio_a7		= gpio_bit<adr_f072::GPIOA, 7>;
		using gpi_a7		= gpio_bit<adr_f072::GPIOA, 7, GPIO_NOT_ALT, GPIO_MODE_IN>;
		using gpipu_a7		= gpio_bit<adr_f072::GPIOA, 7, GPIO_NOT_ALT, GPIO_MODE_INPU>;
		using gpipd_a7		= gpio_bit<adr_f072::GPIOA, 7, GPIO_NOT_ALT, GPIO_MODE_INPD>;
		using gpo_a7		= gpio_bit<adr_f072::GPIOA, 7, GPIO_NOT_ALT, GPIO_MODE_OUT>;
		using adc_a7		= adc_pin<gpio_a7, 7>;
		using comp2_out_a7	= gpio_bit<adr_f072::GPIOA, 7, 7>;
		using i2s1_sd_a7	= gpio_bit<adr_f072::GPIOA, 7, 0>;
		using spi1_mosi_a7	= gpio_bit<adr_f072::GPIOA, 7, 0>;
		using tim14_ch1_a7	= gpio_bit<adr_f072::GPIOA, 7, 4>;
		using tim17_ch1_a7	= gpio_bit<adr_f072::GPIOA, 7, 5>;
		using tim1_ch1n_a7	= gpio_bit<adr_f072::GPIOA, 7, 2>;
		using tim3_ch2_a7	= gpio_bit<adr_f072::GPIOA, 7, 1>;
		using tsc_g2_io4_a7 = gpio_bit<adr_f072::GPIOA, 7, 3>;

		using gpio_a8	   = gpio_bit<adr_f072::GPIOA, 8>;
		using gpi_a8	   = gpio_bit<adr_f072::GPIOA, 8, GPIO_NOT_ALT, GPIO_MODE_IN>;
		using gpipu_a8	   = gpio_bit<adr_f072::GPIOA, 8, GPIO_NOT_ALT, GPIO_MODE_INPU>;
		using gpipd_a8	   = gpio_bit<adr_f072::GPIOA, 8, GPIO_NOT_ALT, GPIO_MODE_INPD>;
		using gpo_a8	   = gpio_bit<adr_f072::GPIOA, 8, GPIO_NOT_ALT, GPIO_MODE_OUT>;
		using crs_sync_a8  = gpio_bit<adr_f072::GPIOA, 8, 4>;
		using rcc_mco_a8   = gpio_bit<adr_f072::GPIOA, 8, 0>;
		using tim1_ch1_a8  = gpio_bit<adr_f072::GPIOA, 8, 2>;
		using usart1_ck_a8 = gpio_bit<adr_f072::GPIOA, 8, 1>;

		using gpio_a9		= gpio_bit<adr_f072::GPIOA, 9>;
		using gpi_a9		= gpio_bit<adr_f072::GPIOA, 9, GPIO_NOT_ALT, GPIO_MODE_IN>;
		using gpipu_a9		= gpio_bit<adr_f072::GPIOA, 9, GPIO_NOT_ALT, GPIO_MODE_INPU>;
		using gpipd_a9		= gpio_bit<adr_f072::GPIOA, 9, GPIO_NOT_ALT, GPIO_MODE_INPD>;
		using gpo_a9		= gpio_bit<adr_f072::GPIOA, 9, GPIO_NOT_ALT, GPIO_MODE_OUT>;
		using dac_exti9_a9	= gpio_bit<adr_f072::GPIOA, 9>;
		using tim15_bkin_a9 = gpio_bit<adr_f072::GPIOA, 9, 0>;
		using tim1_ch2_a9	= gpio_bit<adr_f072::GPIOA, 9, 2>;
		using tsc_g4_io1_a9 = gpio_bit<adr_f072::GPIOA, 9, 3>;
		using usart1_tx_a9	= gpio_bit<adr_f072::GPIOA, 9, 1>;

		using gpio_a10		 = gpio_bit<adr_f072::GPIOA, 10>;
		using gpi_a10		 = gpio_bit<adr_f072::GPIOA, 10, GPIO_NOT_ALT, GPIO_MODE_IN>;
		using gpipu_a10		 = gpio_bit<adr_f072::GPIOA, 10, GPIO_NOT_ALT, GPIO_MODE_INPU>;
		using gpipd_a10		 = gpio_bit<adr_f072::GPIOA, 10, GPIO_NOT_ALT, GPIO_MODE_INPD>;
		using gpo_a10		 = gpio_bit<adr_f072::GPIOA, 10, GPIO_NOT_ALT, GPIO_MODE_OUT>;
		using tim17_bkin_a10 = gpio_bit<adr_f072::GPIOA, 10, 0>;
		using tim1_ch3_a10	 = gpio_bit<adr_f072::GPIOA, 10, 2>;
		using tsc_g4_io2_a10 = gpio_bit<adr_f072::GPIOA, 10, 3>;
		using usart1_rx_a10	 = gpio_bit<adr_f072::GPIOA, 10, 1>;

		using gpio_a11		 = gpio_bit<adr_f072::GPIOA, 11>;
		using gpi_a11		 = gpio_bit<adr_f072::GPIOA, 11, GPIO_NOT_ALT, GPIO_MODE_IN>;
		using gpipu_a11		 = gpio_bit<adr_f072::GPIOA, 11, GPIO_NOT_ALT, GPIO_MODE_INPU>;
		using gpipd_a11		 = gpio_bit<adr_f072::GPIOA, 11, GPIO_NOT_ALT, GPIO_MODE_INPD>;
		using gpo_a11		 = gpio_bit<adr_f072::GPIOA, 11, GPIO_NOT_ALT, GPIO_MODE_OUT>;
		using can_rx_a11	 = gpio_bit<adr_f072::GPIOA, 11, 4>;
		using comp1_out_a11	 = gpio_bit<adr_f072::GPIOA, 11, 7>;
		using tim1_ch4_a11	 = gpio_bit<adr_f072::GPIOA, 11, 2>;
		using tsc_g4_io3_a11 = gpio_bit<adr_f072::GPIOA, 11, 3>;
		using usart1_cts_a11 = gpio_bit<adr_f072::GPIOA, 11, 1>;
		using usb_dm_a11	 = gpio_bit<adr_f072::GPIOA, 11>;

		using gpio_a12		 = gpio_bit<adr_f072::GPIOA, 12>;
		using gpi_a12		 = gpio_bit<adr_f072::GPIOA, 12, GPIO_NOT_ALT, GPIO_MODE_IN>;
		using gpipu_a12		 = gpio_bit<adr_f072::GPIOA, 12, GPIO_NOT_ALT, GPIO_MODE_INPU>;
		using gpipd_a12		 = gpio_bit<adr_f072::GPIOA, 12, GPIO_NOT_ALT, GPIO_MODE_INPD>;
		using gpo_a12		 = gpio_bit<adr_f072::GPIOA, 12, GPIO_NOT_ALT, GPIO_MODE_OUT>;
		using can_tx_a12	 = gpio_bit<adr_f072::GPIOA, 12, 4>;
		using comp2_out_a12	 = gpio_bit<adr_f072::GPIOA, 12, 7>;
		using tim1_etr_a12	 = gpio_bit<adr_f072::GPIOA, 12, 2>;
		using tsc_g4_io4_a12 = gpio_bit<adr_f072::GPIOA, 12, 3>;
		using usart1_de_a12	 = gpio_bit<adr_f072::GPIOA, 12, 1>;
		using usart1_rts_a12 = gpio_bit<adr_f072::GPIOA, 12, 1>;
		using usb_dp_a12	 = gpio_bit<adr_f072::GPIOA, 12>;

		using gpio_a13		= gpio_bit<adr_f072::GPIOA, 13>;
		using gpi_a13		= gpio_bit<adr_f072::GPIOA, 13, GPIO_NOT_ALT, GPIO_MODE_IN>;
		using gpipu_a13		= gpio_bit<adr_f072::GPIOA, 13, GPIO_NOT_ALT, GPIO_MODE_INPU>;
		using gpipd_a13		= gpio_bit<adr_f072::GPIOA, 13, GPIO_NOT_ALT, GPIO_MODE_INPD>;
		using gpo_a13		= gpio_bit<adr_f072::GPIOA, 13, GPIO_NOT_ALT, GPIO_MODE_OUT>;
		using ir_out_a13	= gpio_bit<adr_f072::GPIOA, 13, 1>;
		using sys_swdio_a13 = gpio_bit<adr_f072::GPIOA, 13, 0>;
		using usb_noe_a13	= gpio_bit<adr_f072::GPIOA, 13, 2>;

		using gpio_a14		= gpio_bit<adr_f072::GPIOA, 14>;
		using gpi_a14		= gpio_bit<adr_f072::GPIOA, 14, GPIO_NOT_ALT, GPIO_MODE_IN>;
		using gpipu_a14		= gpio_bit<adr_f072::GPIOA, 14, GPIO_NOT_ALT, GPIO_MODE_INPU>;
		using gpipd_a14		= gpio_bit<adr_f072::GPIOA, 14, GPIO_NOT_ALT, GPIO_MODE_INPD>;
		using gpo_a14		= gpio_bit<adr_f072::GPIOA, 14, GPIO_NOT_ALT, GPIO_MODE_OUT>;
		using sys_swclk_a14 = gpio_bit<adr_f072::GPIOA, 14, 0>;
		using usart2_tx_a14 = gpio_bit<adr_f072::GPIOA, 14, 1>;

		using gpio_a15		 = gpio_bit<adr_f072::GPIOA, 15>;
		using gpi_a15		 = gpio_bit<adr_f072::GPIOA, 15, GPIO_NOT_ALT, GPIO_MODE_IN>;
		using gpipu_a15		 = gpio_bit<adr_f072::GPIOA, 15, GPIO_NOT_ALT, GPIO_MODE_INPU>;
		using gpipd_a15		 = gpio_bit<adr_f072::GPIOA, 15, GPIO_NOT_ALT, GPIO_MODE_INPD>;
		using gpo_a15		 = gpio_bit<adr_f072::GPIOA, 15, GPIO_NOT_ALT, GPIO_MODE_OUT>;
		using i2s1_ws_a15	 = gpio_bit<adr_f072::GPIOA, 15, 0>;
		using spi1_nss_a15	 = gpio_bit<adr_f072::GPIOA, 15, 0>;
		using tim2_ch1_a15	 = gpio_bit<adr_f072::GPIOA, 15, 2>;
		using tim2_etr_a15	 = gpio_bit<adr_f072::GPIOA, 15, 2>;
		using usart2_rx_a15	 = gpio_bit<adr_f072::GPIOA, 15, 1>;
		using usart4_de_a15	 = gpio_bit<adr_f072::GPIOA, 15, 4>;
		using usart4_rts_a15 = gpio_bit<adr_f072::GPIOA, 15, 4>;

		using gpio_b0		= gpio_bit<adr_f072::GPIOB, 0>;
		using gpi_b0		= gpio_bit<adr_f072::GPIOB, 0, GPIO_NOT_ALT, GPIO_MODE_IN>;
		using gpipu_b0		= gpio_bit<adr_f072::GPIOB, 0, GPIO_NOT_ALT, GPIO_MODE_INPU>;
		using gpipd_b0		= gpio_bit<adr_f072::GPIOB, 0, GPIO_NOT_ALT, GPIO_MODE_INPD>;
		using gpo_b0		= gpio_bit<adr_f072::GPIOB, 0, GPIO_NOT_ALT, GPIO_MODE_OUT>;
		using adc_b0		= adc_pin<gpio_b0, 8>;
		using tim1_ch2n_b0	= gpio_bit<adr_f072::GPIOB, 0, 2>;
		using tim3_ch3_b0	= gpio_bit<adr_f072::GPIOB, 0, 1>;
		using tsc_g3_io2_b0 = gpio_bit<adr_f072::GPIOB, 0, 3>;
		using usart3_ck_b0	= gpio_bit<adr_f072::GPIOB, 0, 4>;

		using gpio_b1		= gpio_bit<adr_f072::GPIOB, 1>;
		using gpi_b1		= gpio_bit<adr_f072::GPIOB, 1, GPIO_NOT_ALT, GPIO_MODE_IN>;
		using gpipu_b1		= gpio_bit<adr_f072::GPIOB, 1, GPIO_NOT_ALT, GPIO_MODE_INPU>;
		using gpipd_b1		= gpio_bit<adr_f072::GPIOB, 1, GPIO_NOT_ALT, GPIO_MODE_INPD>;
		using gpo_b1		= gpio_bit<adr_f072::GPIOB, 1, GPIO_NOT_ALT, GPIO_MODE_OUT>;
		using adc_b1		= adc_pin<gpio_b1, 9>;
		using tim14_ch1_b1	= gpio_bit<adr_f072::GPIOB, 1, 0>;
		using tim1_ch3n_b1	= gpio_bit<adr_f072::GPIOB, 1, 2>;
		using tim3_ch4_b1	= gpio_bit<adr_f072::GPIOB, 1, 1>;
		using tsc_g3_io3_b1 = gpio_bit<adr_f072::GPIOB, 1, 3>;
		using usart3_de_b1	= gpio_bit<adr_f072::GPIOB, 1, 4>;
		using usart3_rts_b1 = gpio_bit<adr_f072::GPIOB, 1, 4>;

		using gpio_b2		= gpio_bit<adr_f072::GPIOB, 2>;
		using gpi_b2		= gpio_bit<adr_f072::GPIOB, 2, GPIO_NOT_ALT, GPIO_MODE_IN>;
		using gpipu_b2		= gpio_bit<adr_f072::GPIOB, 2, GPIO_NOT_ALT, GPIO_MODE_INPU>;
		using gpipd_b2		= gpio_bit<adr_f072::GPIOB, 2, GPIO_NOT_ALT, GPIO_MODE_INPD>;
		using gpo_b2		= gpio_bit<adr_f072::GPIOB, 2, GPIO_NOT_ALT, GPIO_MODE_OUT>;
		using tsc_g3_io4_b2 = gpio_bit<adr_f072::GPIOB, 2, 3>;

		using gpio_b3		= gpio_bit<adr_f072::GPIOB, 3>;
		using gpi_b3		= gpio_bit<adr_f072::GPIOB, 3, GPIO_NOT_ALT, GPIO_MODE_IN>;
		using gpipu_b3		= gpio_bit<adr_f072::GPIOB, 3, GPIO_NOT_ALT, GPIO_MODE_INPU>;
		using gpipd_b3		= gpio_bit<adr_f072::GPIOB, 3, GPIO_NOT_ALT, GPIO_MODE_INPD>;
		using gpo_b3		= gpio_bit<adr_f072::GPIOB, 3, GPIO_NOT_ALT, GPIO_MODE_OUT>;
		using i2s1_ck_b3	= gpio_bit<adr_f072::GPIOB, 3, 0>;
		using spi1_sck_b3	= gpio_bit<adr_f072::GPIOB, 3, 0>;
		using tim2_ch2_b3	= gpio_bit<adr_f072::GPIOB, 3, 2>;
		using tsc_g5_io1_b3 = gpio_bit<adr_f072::GPIOB, 3, 3>;

		using gpio_b4		= gpio_bit<adr_f072::GPIOB, 4>;
		using gpi_b4		= gpio_bit<adr_f072::GPIOB, 4, GPIO_NOT_ALT, GPIO_MODE_IN>;
		using gpipu_b4		= gpio_bit<adr_f072::GPIOB, 4, GPIO_NOT_ALT, GPIO_MODE_INPU>;
		using gpipd_b4		= gpio_bit<adr_f072::GPIOB, 4, GPIO_NOT_ALT, GPIO_MODE_INPD>;
		using gpo_b4		= gpio_bit<adr_f072::GPIOB, 4, GPIO_NOT_ALT, GPIO_MODE_OUT>;
		using i2s1_mck_b4	= gpio_bit<adr_f072::GPIOB, 4, 0>;
		using spi1_miso_b4	= gpio_bit<adr_f072::GPIOB, 4, 0>;
		using tim17_bkin_b4 = gpio_bit<adr_f072::GPIOB, 4, 5>;
		using tim3_ch1_b4	= gpio_bit<adr_f072::GPIOB, 4, 1>;
		using tsc_g5_io2_b4 = gpio_bit<adr_f072::GPIOB, 4, 3>;

		using gpio_b5		= gpio_bit<adr_f072::GPIOB, 5>;
		using gpi_b5		= gpio_bit<adr_f072::GPIOB, 5, GPIO_NOT_ALT, GPIO_MODE_IN>;
		using gpipu_b5		= gpio_bit<adr_f072::GPIOB, 5, GPIO_NOT_ALT, GPIO_MODE_INPU>;
		using gpipd_b5		= gpio_bit<adr_f072::GPIOB, 5, GPIO_NOT_ALT, GPIO_MODE_INPD>;
		using gpo_b5		= gpio_bit<adr_f072::GPIOB, 5, GPIO_NOT_ALT, GPIO_MODE_OUT>;
		using i2c1_smba_b5	= gpio_bit<adr_f072::GPIOB, 5, 3>;
		using i2s1_sd_b5	= gpio_bit<adr_f072::GPIOB, 5, 0>;
		using spi1_mosi_b5	= gpio_bit<adr_f072::GPIOB, 5, 0>;
		using sys_wkup6_b5	= gpio_bit<adr_f072::GPIOB, 5>;
		using tim16_bkin_b5 = gpio_bit<adr_f072::GPIOB, 5, 2>;
		using tim3_ch2_b5	= gpio_bit<adr_f072::GPIOB, 5, 1>;

		using gpio_b6		= gpio_bit<adr_f072::GPIOB, 6>;
		using gpi_b6		= gpio_bit<adr_f072::GPIOB, 6, GPIO_NOT_ALT, GPIO_MODE_IN>;
		using gpipu_b6		= gpio_bit<adr_f072::GPIOB, 6, GPIO_NOT_ALT, GPIO_MODE_INPU>;
		using gpipd_b6		= gpio_bit<adr_f072::GPIOB, 6, GPIO_NOT_ALT, GPIO_MODE_INPD>;
		using gpo_b6		= gpio_bit<adr_f072::GPIOB, 6, GPIO_NOT_ALT, GPIO_MODE_OUT>;
		using i2c1_scl_b6	= gpio_bit<adr_f072::GPIOB, 6, 1, GPIO_MODE_OD>;
		using tim16_ch1n_b6 = gpio_bit<adr_f072::GPIOB, 6, 2>;
		using tsc_g5_io3_b6 = gpio_bit<adr_f072::GPIOB, 6, 3>;
		using usart1_tx_b6	= gpio_bit<adr_f072::GPIOB, 6, 0>;

		using gpio_b7		= gpio_bit<adr_f072::GPIOB, 7>;
		using gpi_b7		= gpio_bit<adr_f072::GPIOB, 7, GPIO_NOT_ALT, GPIO_MODE_IN>;
		using gpipu_b7		= gpio_bit<adr_f072::GPIOB, 7, GPIO_NOT_ALT, GPIO_MODE_INPU>;
		using gpipd_b7		= gpio_bit<adr_f072::GPIOB, 7, GPIO_NOT_ALT, GPIO_MODE_INPD>;
		using gpo_b7		= gpio_bit<adr_f072::GPIOB, 7, GPIO_NOT_ALT, GPIO_MODE_OUT>;
		using i2c1_sda_b7	= gpio_bit<adr_f072::GPIOB, 7, 1, GPIO_MODE_OD>;
		using tim17_ch1n_b7 = gpio_bit<adr_f072::GPIOB, 7, 2>;
		using tsc_g5_io4_b7 = gpio_bit<adr_f072::GPIOB, 7, 3>;
		using usart1_rx_b7	= gpio_bit<adr_f072::GPIOB, 7, 0>;
		using usart4_cts_b7 = gpio_bit<adr_f072::GPIOB, 7, 4>;

		using gpio_b8	   = gpio_bit<adr_f072::GPIOB, 8>;
		using gpi_b8	   = gpio_bit<adr_f072::GPIOB, 8, GPIO_NOT_ALT, GPIO_MODE_IN>;
		using gpipu_b8	   = gpio_bit<adr_f072::GPIOB, 8, GPIO_NOT_ALT, GPIO_MODE_INPU>;
		using gpipd_b8	   = gpio_bit<adr_f072::GPIOB, 8, GPIO_NOT_ALT, GPIO_MODE_INPD>;
		using gpo_b8	   = gpio_bit<adr_f072::GPIOB, 8, GPIO_NOT_ALT, GPIO_MODE_OUT>;
		using can_rx_b8	   = gpio_bit<adr_f072::GPIOB, 8, 4>;
		using cec_b8	   = gpio_bit<adr_f072::GPIOB, 8, 0>;
		using i2c1_scl_b8  = gpio_bit<adr_f072::GPIOB, 8, 1, GPIO_MODE_OD>;
		using tim16_ch1_b8 = gpio_bit<adr_f072::GPIOB, 8, 2>;
		using tsc_sync_b8  = gpio_bit<adr_f072::GPIOB, 8, 3>;

		using gpio_b9	   = gpio_bit<adr_f072::GPIOB, 9>;
		using gpi_b9	   = gpio_bit<adr_f072::GPIOB, 9, GPIO_NOT_ALT, GPIO_MODE_IN>;
		using gpipu_b9	   = gpio_bit<adr_f072::GPIOB, 9, GPIO_NOT_ALT, GPIO_MODE_INPU>;
		using gpipd_b9	   = gpio_bit<adr_f072::GPIOB, 9, GPIO_NOT_ALT, GPIO_MODE_INPD>;
		using gpo_b9	   = gpio_bit<adr_f072::GPIOB, 9, GPIO_NOT_ALT, GPIO_MODE_OUT>;
		using can_tx_b9	   = gpio_bit<adr_f072::GPIOB, 9, 4>;
		using dac_exti9_b9 = gpio_bit<adr_f072::GPIOB, 9>;
		using i2c1_sda_b9  = gpio_bit<adr_f072::GPIOB, 9, 1, GPIO_MODE_OD>;
		using i2s2_ws_b9   = gpio_bit<adr_f072::GPIOB, 9, 5>;
		using ir_out_b9	   = gpio_bit<adr_f072::GPIOB, 9, 0>;
		using spi2_nss_b9  = gpio_bit<adr_f072::GPIOB, 9, 5>;
		using tim17_ch1_b9 = gpio_bit<adr_f072::GPIOB, 9, 2>;

		using gpio_b10		= gpio_bit<adr_f072::GPIOB, 10>;
		using gpi_b10		= gpio_bit<adr_f072::GPIOB, 10, GPIO_NOT_ALT, GPIO_MODE_IN>;
		using gpipu_b10		= gpio_bit<adr_f072::GPIOB, 10, GPIO_NOT_ALT, GPIO_MODE_INPU>;
		using gpipd_b10		= gpio_bit<adr_f072::GPIOB, 10, GPIO_NOT_ALT, GPIO_MODE_INPD>;
		using gpo_b10		= gpio_bit<adr_f072::GPIOB, 10, GPIO_NOT_ALT, GPIO_MODE_OUT>;
		using cec_b10		= gpio_bit<adr_f072::GPIOB, 10, 0>;
		using i2c2_scl_b10	= gpio_bit<adr_f072::GPIOB, 10, 1, GPIO_MODE_OD>;
		using i2s2_ck_b10	= gpio_bit<adr_f072::GPIOB, 10, 5>;
		using spi2_sck_b10	= gpio_bit<adr_f072::GPIOB, 10, 5>;
		using tim2_ch3_b10	= gpio_bit<adr_f072::GPIOB, 10, 2>;
		using tsc_sync_b10	= gpio_bit<adr_f072::GPIOB, 10, 3>;
		using usart3_tx_b10 = gpio_bit<adr_f072::GPIOB, 10, 4>;

		using gpio_b11		 = gpio_bit<adr_f072::GPIOB, 11>;
		using gpi_b11		 = gpio_bit<adr_f072::GPIOB, 11, GPIO_NOT_ALT, GPIO_MODE_IN>;
		using gpipu_b11		 = gpio_bit<adr_f072::GPIOB, 11, GPIO_NOT_ALT, GPIO_MODE_INPU>;
		using gpipd_b11		 = gpio_bit<adr_f072::GPIOB, 11, GPIO_NOT_ALT, GPIO_MODE_INPD>;
		using gpo_b11		 = gpio_bit<adr_f072::GPIOB, 11, GPIO_NOT_ALT, GPIO_MODE_OUT>;
		using i2c2_sda_b11	 = gpio_bit<adr_f072::GPIOB, 11, 1, GPIO_MODE_OD>;
		using tim2_ch4_b11	 = gpio_bit<adr_f072::GPIOB, 11, 2>;
		using tsc_g6_io1_b11 = gpio_bit<adr_f072::GPIOB, 11, 3>;
		using usart3_rx_b11	 = gpio_bit<adr_f072::GPIOB, 11, 4>;

		using gpio_b12		 = gpio_bit<adr_f072::GPIOB, 12>;
		using gpi_b12		 = gpio_bit<adr_f072::GPIOB, 12, GPIO_NOT_ALT, GPIO_MODE_IN>;
		using gpipu_b12		 = gpio_bit<adr_f072::GPIOB, 12, GPIO_NOT_ALT, GPIO_MODE_INPU>;
		using gpipd_b12		 = gpio_bit<adr_f072::GPIOB, 12, GPIO_NOT_ALT, GPIO_MODE_INPD>;
		using gpo_b12		 = gpio_bit<adr_f072::GPIOB, 12, GPIO_NOT_ALT, GPIO_MODE_OUT>;
		using i2s2_ws_b12	 = gpio_bit<adr_f072::GPIOB, 12, 0>;
		using spi2_nss_b12	 = gpio_bit<adr_f072::GPIOB, 12, 0>;
		using tim15_bkin_b12 = gpio_bit<adr_f072::GPIOB, 12, 5>;
		using tim1_bkin_b12	 = gpio_bit<adr_f072::GPIOB, 12, 2>;
		using tsc_g6_io2_b12 = gpio_bit<adr_f072::GPIOB, 12, 3>;
		using usart3_ck_b12	 = gpio_bit<adr_f072::GPIOB, 12, 4>;

		using gpio_b13		 = gpio_bit<adr_f072::GPIOB, 13>;
		using gpi_b13		 = gpio_bit<adr_f072::GPIOB, 13, GPIO_NOT_ALT, GPIO_MODE_IN>;
		using gpipu_b13		 = gpio_bit<adr_f072::GPIOB, 13, GPIO_NOT_ALT, GPIO_MODE_INPU>;
		using gpipd_b13		 = gpio_bit<adr_f072::GPIOB, 13, GPIO_NOT_ALT, GPIO_MODE_INPD>;
		using gpo_b13		 = gpio_bit<adr_f072::GPIOB, 13, GPIO_NOT_ALT, GPIO_MODE_OUT>;
		using i2c2_scl_b13	 = gpio_bit<adr_f072::GPIOB, 13, 5, GPIO_MODE_OD>;
		using i2s2_ck_b13	 = gpio_bit<adr_f072::GPIOB, 13, 0>;
		using spi2_sck_b13	 = gpio_bit<adr_f072::GPIOB, 13, 0>;
		using tim1_ch1n_b13	 = gpio_bit<adr_f072::GPIOB, 13, 2>;
		using tsc_g6_io3_b13 = gpio_bit<adr_f072::GPIOB, 13, 3>;
		using usart3_cts_b13 = gpio_bit<adr_f072::GPIOB, 13, 4>;

		using gpio_b14		 = gpio_bit<adr_f072::GPIOB, 14>;
		using gpi_b14		 = gpio_bit<adr_f072::GPIOB, 14, GPIO_NOT_ALT, GPIO_MODE_IN>;
		using gpipu_b14		 = gpio_bit<adr_f072::GPIOB, 14, GPIO_NOT_ALT, GPIO_MODE_INPU>;
		using gpipd_b14		 = gpio_bit<adr_f072::GPIOB, 14, GPIO_NOT_ALT, GPIO_MODE_INPD>;
		using gpo_b14		 = gpio_bit<adr_f072::GPIOB, 14, GPIO_NOT_ALT, GPIO_MODE_OUT>;
		using i2c2_sda_b14	 = gpio_bit<adr_f072::GPIOB, 14, 5, GPIO_MODE_OD>;
		using i2s2_mck_b14	 = gpio_bit<adr_f072::GPIOB, 14, 0>;
		using spi2_miso_b14	 = gpio_bit<adr_f072::GPIOB, 14, 0>;
		using tim15_ch1_b14	 = gpio_bit<adr_f072::GPIOB, 14, 1>;
		using tim1_ch2n_b14	 = gpio_bit<adr_f072::GPIOB, 14, 2>;
		using tsc_g6_io4_b14 = gpio_bit<adr_f072::GPIOB, 14, 3>;
		using usart3_de_b14	 = gpio_bit<adr_f072::GPIOB, 14, 4>;
		using usart3_rts_b14 = gpio_bit<adr_f072::GPIOB, 14, 4>;

		using gpio_b15		 = gpio_bit<adr_f072::GPIOB, 15>;
		using gpi_b15		 = gpio_bit<adr_f072::GPIOB, 15, GPIO_NOT_ALT, GPIO_MODE_IN>;
		using gpipu_b15		 = gpio_bit<adr_f072::GPIOB, 15, GPIO_NOT_ALT, GPIO_MODE_INPU>;
		using gpipd_b15		 = gpio_bit<adr_f072::GPIOB, 15, GPIO_NOT_ALT, GPIO_MODE_INPD>;
		using gpo_b15		 = gpio_bit<adr_f072::GPIOB, 15, GPIO_NOT_ALT, GPIO_MODE_OUT>;
		using i2s2_sd_b15	 = gpio_bit<adr_f072::GPIOB, 15, 0>;
		using rtc_refin_b15	 = gpio_bit<adr_f072::GPIOB, 15>;
		using spi2_mosi_b15	 = gpio_bit<adr_f072::GPIOB, 15, 0>;
		using sys_wkup7_b15	 = gpio_bit<adr_f072::GPIOB, 15>;
		using tim15_ch1n_b15 = gpio_bit<adr_f072::GPIOB, 15, 3>;
		using tim15_ch2_b15	 = gpio_bit<adr_f072::GPIOB, 15, 1>;
		using tim1_ch3n_b15	 = gpio_bit<adr_f072::GPIOB, 15, 2>;

		using gpio_c13			= gpio_bit<adr_f072::GPIOC, 13>;
		using gpi_c13			= gpio_bit<adr_f072::GPIOC, 13, GPIO_NOT_ALT, GPIO_MODE_IN>;
		using gpipu_c13			= gpio_bit<adr_f072::GPIOC, 13, GPIO_NOT_ALT, GPIO_MODE_INPU>;
		using gpipd_c13			= gpio_bit<adr_f072::GPIOC, 13, GPIO_NOT_ALT, GPIO_MODE_INPD>;
		using gpo_c13			= gpio_bit<adr_f072::GPIOC, 13, GPIO_NOT_ALT, GPIO_MODE_OUT>;
		using rtc_out_alarm_c13 = gpio_bit<adr_f072::GPIOC, 13>;
		using rtc_out_calib_c13 = gpio_bit<adr_f072::GPIOC, 13>;
		using rtc_tamp1_c13		= gpio_bit<adr_f072::GPIOC, 13>;
		using rtc_ts_c13		= gpio_bit<adr_f072::GPIOC, 13>;
		using sys_wkup2_c13		= gpio_bit<adr_f072::GPIOC, 13>;

		using gpio_c14		   = gpio_bit<adr_f072::GPIOC, 14>;
		using gpi_c14		   = gpio_bit<adr_f072::GPIOC, 14, GPIO_NOT_ALT, GPIO_MODE_IN>;
		using gpipu_c14		   = gpio_bit<adr_f072::GPIOC, 14, GPIO_NOT_ALT, GPIO_MODE_INPU>;
		using gpipd_c14		   = gpio_bit<adr_f072::GPIOC, 14, GPIO_NOT_ALT, GPIO_MODE_INPD>;
		using gpo_c14		   = gpio_bit<adr_f072::GPIOC, 14, GPIO_NOT_ALT, GPIO_MODE_OUT>;
		using rcc_osc32_in_c14 = gpio_bit<adr_f072::GPIOC, 14>;

		using gpio_c15			= gpio_bit<adr_f072::GPIOC, 15>;
		using gpi_c15			= gpio_bit<adr_f072::GPIOC, 15, GPIO_NOT_ALT, GPIO_MODE_IN>;
		using gpipu_c15			= gpio_bit<adr_f072::GPIOC, 15, GPIO_NOT_ALT, GPIO_MODE_INPU>;
		using gpipd_c15			= gpio_bit<adr_f072::GPIOC, 15, GPIO_NOT_ALT, GPIO_MODE_INPD>;
		using gpo_c15			= gpio_bit<adr_f072::GPIOC, 15, GPIO_NOT_ALT, GPIO_MODE_OUT>;
		using rcc_osc32_out_c15 = gpio_bit<adr_f072::GPIOC, 15>;

		using gpio_f0		= gpio_bit<adr_f072::GPIOF, 0>;
		using gpi_f0		= gpio_bit<adr_f072::GPIOF, 0, GPIO_NOT_ALT, GPIO_MODE_IN>;
		using gpipu_f0		= gpio_bit<adr_f072::GPIOF, 0, GPIO_NOT_ALT, GPIO_MODE_INPU>;
		using gpipd_f0		= gpio_bit<adr_f072::GPIOF, 0, GPIO_NOT_ALT, GPIO_MODE_INPD>;
		using gpo_f0		= gpio_bit<adr_f072::GPIOF, 0, GPIO_NOT_ALT, GPIO_MODE_OUT>;
		using crs_sync_f0	= gpio_bit<adr_f072::GPIOF, 0, 0>;
		using rcc_osc_in_f0 = gpio_bit<adr_f072::GPIOF, 0>;

		using gpio_f1		 = gpio_bit<adr_f072::GPIOF, 1>;
		using gpi_f1		 = gpio_bit<adr_f072::GPIOF, 1, GPIO_NOT_ALT, GPIO_MODE_IN>;
		using gpipu_f1		 = gpio_bit<adr_f072::GPIOF, 1, GPIO_NOT_ALT, GPIO_MODE_INPU>;
		using gpipd_f1		 = gpio_bit<adr_f072::GPIOF, 1, GPIO_NOT_ALT, GPIO_MODE_INPD>;
		using gpo_f1		 = gpio_bit<adr_f072::GPIOF, 1, GPIO_NOT_ALT, GPIO_MODE_OUT>;
		using rcc_osc_out_f1 = gpio_bit<adr_f072::GPIOF, 1>;
	};
} // namespace lac

/* Copyright (C) Noise Engineering
 * SPDX-License-Identifier: MIT
 */

#pragma once
#include <cstdint>

#include <utl/bitfield.h>
#include <utl/bitflag.h>
#include <utl/bits.h>
#include <utl/bug.h>

namespace lac
{
	struct reg_f0_rcc
	{
		volatile uint32_t CR;
		volatile uint32_t CFGR;
		volatile uint32_t CIR;
		volatile uint32_t APB2RSTR;
		volatile uint32_t APB1RSTR;
		volatile uint32_t AHBENR;
		volatile uint32_t APB2ENR;
		volatile uint32_t APB1ENR;
		volatile uint32_t BDCR;
		volatile uint32_t CSR;
		volatile uint32_t AHBRSTR;
		volatile uint32_t CFGR2;
		volatile uint32_t CFGR3;
		volatile uint32_t CR2;

		using CR_PLLRDY	 = bitflag<25>;
		using CR_PLLON	 = bitflag<24>;
		using CR_CSSON	 = bitflag<29>;
		using CR_HSEBYP	 = bitflag<18>;
		using CR_HSERDY	 = bitflag<17>;
		using CR_HSEON	 = bitflag<16>;
		using CR_HSICAL	 = bitfield<8, 8>;
		using CR_HSITRIM = bitfield<3, 5>;
		using CR_HSIRDY	 = bitflag<1>;
		using CR_HSION	 = bitflag<0>;

		using CFGR_PLLNODIV = bitflag<31>;
		using CFGR_MCOPRE	= bitfield<28, 3>;
		using CFGR_MCO		= bitfield<24, 4>;
		using CFGR_PLLMUL	= bitfield<18, 4>;
		using CFGR_PLLXTPRE = bitflag<17>;
		using CFGR_PLLSRC	= bitfield<15, 2>;
		using CFGR_ADCPRE	= bitflag<14>;
		using CFGR_PPRE		= bitfield<8, 3>;
		using CFGR_HPRE		= bitfield<4, 4>;
		using CFGR_SWS		= bitfield<2, 2>;
		using CFGR_SW		= bitfield<0, 2>;

		using CIR_CSSC		 = bitflag<23>;
		using CIR_HSI48RDYC	 = bitflag<22>;
		using CIR_HSI14RDYC	 = bitflag<21>;
		using CIR_PLLRDYC	 = bitflag<20>;
		using CIR_HSERDYC	 = bitflag<19>;
		using CIR_HSIRDYC	 = bitflag<18>;
		using CIR_LSERDYC	 = bitflag<17>;
		using CIR_LSIRDYC	 = bitflag<16>;
		using CIR_HSI48RDYIE = bitflag<14>;
		using CIR_HSI14RDYIE = bitflag<13>;
		using CIR_PLLRDYIE	 = bitflag<12>;
		using CIR_HSERDYIE	 = bitflag<11>;
		using CIR_HSIRDYIE	 = bitflag<10>;
		using CIR_LSERDYIE	 = bitflag<9>;
		using CIR_LSIRDYIE	 = bitflag<8>;
		using CIR_CSSF		 = bitflag<7>;
		using CIR_HSI48RDYF	 = bitflag<6>;
		using CIR_HSI14RDYF	 = bitflag<5>;
		using CIR_PLLRDYF	 = bitflag<4>;
		using CIR_HSERDYF	 = bitflag<3>;
		using CIR_HSIRDYF	 = bitflag<2>;
		using CIR_LSERDYF	 = bitflag<1>;
		using CIR_LSIRDYF	 = bitflag<0>;

		using APB2RSTR_DBGMCURST = bitflag<22>;
		using APB2RSTR_TIM17RST	 = bitflag<18>;
		using APB2RSTR_TIM16RST	 = bitflag<17>;
		using APB2RSTR_TIM15RST	 = bitflag<16>;
		using APB2RSTR_USART1RST = bitflag<14>;
		using APB2RSTR_SPI1RST	 = bitflag<12>;
		using APB2RSTR_TIM1RST	 = bitflag<11>;
		using APB2RSTR_ADCRST	 = bitflag<9>;
		using APB2RSTR_USART8RST = bitflag<7>;
		using APB2RSTR_USART7RST = bitflag<6>;
		using APB2RSTR_USART6RST = bitflag<5>;
		using APB2RSTR_SYSCFGRST = bitflag<0>;

		using APB1RSTR_CECRST	 = bitflag<30>;
		using APB1RSTR_DACRST	 = bitflag<29>;
		using APB1RSTR_PWRRST	 = bitflag<28>;
		using APB1RSTR_CRSRST	 = bitflag<27>;
		using APB1RSTR_CANRST	 = bitflag<25>;
		using APB1RSTR_USBRST	 = bitflag<23>;
		using APB1RSTR_I2C2RST	 = bitflag<22>;
		using APB1RSTR_I2C1RST	 = bitflag<21>;
		using APB1RSTR_USART5RST = bitflag<20>;
		using APB1RSTR_USART4RST = bitflag<19>;
		using APB1RSTR_USART3RST = bitflag<18>;
		using APB1RSTR_USART2RST = bitflag<17>;
		using APB1RSTR_SPI2RST	 = bitflag<14>;
		using APB1RSTR_WWDGRST	 = bitflag<11>;
		using APB1RSTR_TIM14RST	 = bitflag<8>;
		using APB1RSTR_TIM7RST	 = bitflag<5>;
		using APB1RSTR_TIM6RST	 = bitflag<4>;
		using APB1RSTR_TIM3RST	 = bitflag<1>;
		using APB1RSTR_TIM2RST	 = bitflag<0>;

		using AHBENR_TSCEN	  = bitflag<24>;
		using AHBENR_IOPFEN	  = bitflag<22>;
		using AHBENR_IOPEEN	  = bitflag<21>;
		using AHBENR_IOPDEN	  = bitflag<20>;
		using AHBENR_IOPCEN	  = bitflag<19>;
		using AHBENR_IOPBEN	  = bitflag<18>;
		using AHBENR_IOPAEN	  = bitflag<17>;
		using AHBENR_IPEN_ALL = bitfield<17, 6>;
		using AHBENR_CRCEN	  = bitflag<6>;
		using AHBENR_FLITFEN  = bitflag<4>;
		using AHBENR_SRAMEN	  = bitflag<2>;
		using AHBENR_DMA2EN	  = bitflag<1>;
		using AHBENR_DMAEN	  = bitflag<0>;

		using APB2ENR_DBGMCUEN	   = bitflag<22>;
		using APB2ENR_TIM17EN	   = bitflag<18>;
		using APB2ENR_TIM16EN	   = bitflag<17>;
		using APB2ENR_TIM15EN	   = bitflag<16>;
		using APB2ENR_USART1EN	   = bitflag<14>;
		using APB2ENR_SPI1EN	   = bitflag<12>;
		using APB2ENR_TIM1EN	   = bitflag<11>;
		using APB2ENR_ADCEN		   = bitflag<9>;
		using APB2ENR_USART8EN	   = bitflag<7>;
		using APB2ENR_USART7EN	   = bitflag<6>;
		using APB2ENR_USART6EN	   = bitflag<5>;
		using APB2ENR_SYSCFGCOMPEN = bitflag<0>;

		using APB1ENR_CECEN	   = bitflag<30>;
		using APB1ENR_DACEN	   = bitflag<29>;
		using APB1ENR_PWREN	   = bitflag<28>;
		using APB1ENR_CRSEN	   = bitflag<27>;
		using APB1ENR_CANEN	   = bitflag<25>;
		using APB1ENR_USBEN	   = bitflag<23>;
		using APB1ENR_I2C2EN   = bitflag<22>;
		using APB1ENR_I2C1EN   = bitflag<21>;
		using APB1ENR_USART5EN = bitflag<20>;
		using APB1ENR_USART4EN = bitflag<19>;
		using APB1ENR_USART3EN = bitflag<18>;
		using APB1ENR_USART2EN = bitflag<17>;
		using APB1ENR_SPI2EN   = bitflag<14>;
		using APB1ENR_WWDGEN   = bitflag<11>;
		using APB1ENR_TIM14EN  = bitflag<8>;
		using APB1ENR_TIM7EN   = bitflag<5>;
		using APB1ENR_TIM6EN   = bitflag<4>;
		using APB1ENR_TIM3EN   = bitflag<1>;
		using APB1ENR_TIM2EN   = bitflag<0>;

		using BDCR_BDRST  = bitflag<16>;
		using BDCR_RTCEN  = bitflag<15>;
		using BDCR_RTCSEL = bitfield<8, 2>;
		using BDCR_LSEDRV = bitfield<3, 2>;
		using BDCR_LSEBYP = bitflag<2>;
		using BDCR_LSERDY = bitflag<1>;
		using BDCR_LSEON  = bitflag<0>;

		using CSR_BDRST		 = bitflag<31>;
		using CSR_WWDGRSTF	 = bitflag<30>;
		using CSR_IWDGRSTF	 = bitflag<29>;
		using CSR_SFTRSTF	 = bitflag<28>;
		using CSR_PORRSTF	 = bitflag<27>;
		using CSR_PINRSTF	 = bitflag<26>;
		using CSR_OBLRSTF	 = bitflag<25>;
		using CSR_RMVF		 = bitflag<24>;
		using CSR_V18PWRRSTF = bitflag<23>;
		using CSR_LSIRDY	 = bitflag<1>;
		using CSR_LSION		 = bitflag<0>;

		using AHBRSTR_TSCRST  = bitflag<31>;
		using AHBRSTR_IOPFRST = bitflag<30>;
		using AHBRSTR_IOPERST = bitflag<29>;
		using AHBRSTR_IOPDRST = bitflag<28>;
		using AHBRSTR_IOPCRST = bitflag<27>;
		using AHBRSTR_IOPBRST = bitflag<26>;
		using AHBRSTR_IOPARST = bitflag<25>;

		using CFGR2_PREDIV = bitfield<0, 4>;

		using CFGR3_USART3SW = bitfield<18, 2>;
		using CFGR3_USART2SW = bitfield<16, 2>;
		using CFGR3_ADCSW	 = bitflag<8>;
		using CFGR3_USBSW	 = bitflag<7>;
		using CFGR3_CECSW	 = bitflag<6>;
		using CFGR3_I2C1SW	 = bitflag<4>;
		using CFGR3_USART1SW = bitfield<0, 2>;

		using CR2_HSI48CAL	= bitfield<24, 8>;
		using CR2_HSI48RDY	= bitflag<17>;
		using CR2_HSI48ON	= bitflag<16>;
		using CR2_HSI14CAL	= bitfield<8, 8>;
		using CR2_HSI14TRIM = bitfield<3, 5>;
		using CR2_HSI14DIS	= bitflag<2>;
		using CR2_HSI14RDY	= bitflag<1>;
		using CR2_HSI14ON	= bitflag<0>;

		void enable_syscfg() { bits::reg_setdly(APB2ENR, APB2ENR_SYSCFGCOMPEN::BIT); }
		void enable_pwrclk() { bits::reg_setdly(APB1ENR, APB1ENR_PWREN::BIT); }
		void enable_dma1() { bits::reg_setdly(AHBENR, AHBENR_DMAEN::BIT); }
		void enable_dma2() { bits::reg_setdly(AHBENR, AHBENR_DMA2EN::BIT); }
		void enable_i2c1() { bits::reg_setdly(APB1ENR, APB1ENR_I2C1EN::BIT); }
		void reset_i2c1() { bits::reg_setdly(APB1RSTR, APB1RSTR_I2C1RST::BIT); }
		void enable_i2c2() { bits::reg_setdly(APB1ENR, APB1ENR_I2C2EN::BIT); }
		void enable_usart1() { bits::reg_setdly(APB2ENR, APB2ENR_USART1EN::BIT); }
		void enable_usart2() { bits::reg_setdly(APB1ENR, APB1ENR_USART2EN::BIT); }
		void enable_usart3() { bits::reg_setdly(APB1ENR, APB1ENR_USART3EN::BIT); }
		void enable_usart4() { bits::reg_setdly(APB1ENR, APB1ENR_USART4EN::BIT); }
		void enable_tim1() { bits::reg_setdly(APB2ENR, APB2ENR_TIM1EN::BIT); }
		void enable_tim2() { bits::reg_setdly(APB1ENR, APB1ENR_TIM2EN::BIT); }
		void enable_tim3() { bits::reg_setdly(APB1ENR, APB1ENR_TIM3EN::BIT); }
		void enable_tim14() { bits::reg_setdly(APB1ENR, APB1ENR_TIM14EN::BIT); }
		void enable_tim16() { bits::reg_setdly(APB2ENR, APB2ENR_TIM16EN::BIT); }
		void enable_tim17() { bits::reg_setdly(APB2ENR, APB2ENR_TIM17EN::BIT); }
		void enable_adc() { bits::reg_setdly(APB2ENR, APB2ENR_ADCEN::BIT); }
		void enable_spi1() { bits::reg_setdly(APB2ENR, reg_f0_rcc::APB2ENR_SPI1EN::BIT); }
		void enable_spi2() { bits::reg_setdly(APB1ENR, reg_f0_rcc::APB1ENR_SPI2EN::BIT); }

		void enable_gpio_all() { bits::reg_set(AHBENR, AHBENR_IPEN_ALL::MSK); }

		void enable_hsi48()
		{
			bits::reg_set(CR2, CR2_HSI48ON::BIT);

			while(!(CR2 & CR2_HSI48RDY::BIT))
				;
		}

		void set_hsi48()
		{
			CFGR_PPRE::set(CFGR, 0);
			CFGR_HPRE::set(CFGR, 0);
			CFGR_SW::set(CFGR, 3);
		}

		void enable_hclk(int div) { bits::reg_clrset(CFGR, 3 << 4, (div & 0xF) << 4); }

		constexpr void enable_sysclk() {}

		void set_ahb_shift(uint32_t div) { CFGR_HPRE::set(CFGR, div + 7); }

		uint32_t get_ahb_shift() { return CFGR_HPRE::get(CFGR) > 7 ? CFGR_HPRE::get(CFGR) - 7 : 0; }

		void set_apb_shift(uint32_t val) { CFGR_PPRE::set(CFGR, val); }

		uint32_t get_apb_shift() { return CFGR_PPRE::get(CFGR) > 3 ? CFGR_PPRE::get(CFGR) - 3 : 0; }

		enum src_pll
		{
			SRC_PLL_HSI	 = 1,
			SRC_PLL_HSE	 = 2,
			SRC_PLL_HS48 = 3
		};
		void	 set_src_pll(src_pll src) { CFGR_PLLSRC::set(CFGR, src); }
		src_pll	 get_src_pll() { return (src_pll)CFGR_PLLSRC::get(CFGR); }
		void	 set_pll_div(uint32_t div) { CFGR2_PREDIV::set(CFGR2, div - 1); }
		uint32_t get_pll_div() { return CFGR2_PREDIV::get(CFGR2) + 1; }
		void	 set_pll_mul(uint32_t mul) { CFGR_PLLMUL::set(CFGR, mul - 2); }
		uint32_t get_pll_mul()
		{
			uint32_t mul = CFGR_PLLMUL::get(CFGR) + 2;
			lac_assert(mul <= 16);
			return mul;
		}

		enum src_sys_clk
		{
			SRC_SYS_HSI,
			SRC_SYS_HSE,
			SRC_SYS_PLL,
			SRC_SYS_HSI48,
		};
		void		set_src_sys(src_sys_clk src) { CFGR_SW::set(CFGR, src); }
		src_sys_clk get_src_sys() { return (src_sys_clk)CFGR_SW::get(CFGR); }

		enum src_rtc
		{
			SRC_RTC_NONE,
			SRC_RTC_LSE,
			SRC_RTC_LSI,
			SRC_RTC_HSE
		};
		void	set_src_rtc(src_rtc src) { BDCR_RTCSEL::set(BDCR, src); }
		src_rtc get_src_rtc() { return (src_rtc)BDCR_RTCSEL::get(BDCR); }

		enum src_i2c1
		{
			SRC_I2C1_HSI,
			SRC_I2C1_SYS,
		};

		void	 set_src_i2c1(src_i2c1 src) { CFGR3_I2C1SW::set(CFGR3, src != 0); }
		src_i2c1 get_src_i2c1() { return (src_i2c1)CFGR3_I2C1SW::get(CFGR3); }

		enum src_usb
		{
			SRC_USB_HSI48,
			SRC_USB_PLL
		};

		void	set_src_usb(src_usb src) { CFGR3_USBSW::set(CFGR3, src != 0); }
		src_usb get_src_usb() { return (src_usb)CFGR3_USBSW::get(CFGR3); }

		enum src_usart
		{
			SRC_USART_SYS,
			SRC_USART_HSI,
			SRC_USART_LSE,
			SRC_USART_PCLK,
		};

		void set_src_usart1(src_usart src) { CFGR3_USART1SW::set(CFGR3, src != 0); }

		src_usart get_src_usart1() { return (src_usart)CFGR3_USART1SW::get(CFGR3); }

		void set_src_usart2(src_usart src) { CFGR3_USART2SW::set(CFGR3, src != 0); }

		src_usart get_src_usart2() { return (src_usart)CFGR3_USART2SW::get(CFGR3); }

		void set_src_usart3(src_usart src) { CFGR3_USART2SW::set(CFGR3, src != 0); }

		src_usart get_src_usart3() { return (src_usart)CFGR3_USART3SW::get(CFGR3); }

		src_usart get_src_usart4()
		{
			return get_src_usart3(); //this is a mystery
		}

		enum src_cec
		{
			SRC_CEC_HSI,
			SRC_CEC_LSE
		};

		void	set_src_cec(src_cec src) { CFGR3_CECSW::set(CFGR3, src != 0); }
		src_cec get_src_cec() { return (src_cec)CFGR3_CECSW::get(CFGR3); }

		enum src_mco
		{
			SRC_MCO_PLL,
			SRC_MCO_HSI,
			SRC_MCO_HSI48,
			SRC_MCO_HSI14,
			SRC_MCO_HSE,
			SRC_MCO_LSI,
			SRC_MCO_LSE,
			SRC_MCO_SYS,
		};

		void	set_src_mco(src_mco src) { CFGR_MCO::set(CFGR, src); }
		src_mco get_src_mco() { return (src_mco)CFGR_MCO::get(CFGR); }

		int get_mco_pll_shift() { return CFGR_PLLNODIV::get(CFGR) ? 0 : 1; }
		int get_mco_shift() { return CFGR_MCOPRE::get(CFGR); }

		void reset_usb()
		{
			APB1RSTR_USBRST::set(APB1RSTR);
			APB1RSTR_USBRST::clr(APB1RSTR);
		}

		void enable_usb() { APB1ENR_USBEN::set(APB1ENR); }

		void enable_crs() { APB1ENR_CRSEN::set(APB1ENR); }
	};

	using reg_rcc = reg_f0_rcc;

} // namespace lac
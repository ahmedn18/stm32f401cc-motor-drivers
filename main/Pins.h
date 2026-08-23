#pragma once

#include <Arduino.h>

// STM32F401CC (Black Pill) pin map.
//
// Every PWM pin below is a default, non-complementary TIM4 channel, so all
// three drivers switch from a single timer at a single frequency.
//
// Deliberately avoided:
//   - PA11 / PA12          USB D-/D+
//   - PA13 / PA14          SWDIO / SWCLK
//   - PA0                  KEY button
//   - PB2                  BOOT1
//   - PC13                 onboard LED
//   - every TIMx_CHxN pin  (PA7, PB0, PB1, PB13, PB14, PB15) - a complementary
//                          channel drives an inverted duty cycle, so PB13/PB14
//                          are used here as plain GPIO only, never as PWM.

// L298N
constexpr int L298N_IN1_PIN = PB12;   // GPIO
constexpr int L298N_IN2_PIN = PB13;   // GPIO
constexpr int L298N_ENA_PIN = PB6;    // TIM4_CH1

// Cytron MD10A
constexpr int CYTRON_DIR_PIN = PB14;  // GPIO
constexpr int CYTRON_PWM_PIN = PB7;   // TIM4_CH2

// BTS7960
constexpr int BTS_RPWM_PIN = PB8;     // TIM4_CH3
constexpr int BTS_LPWM_PIN = PB9;     // TIM4_CH4

// 20 kHz keeps the switching noise above the audible range.
constexpr uint32_t PWM_FREQUENCY_HZ = 20000;

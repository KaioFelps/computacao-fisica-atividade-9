#include "arduino_servormotor.hpp"
#include "arduino_setup.hpp"
#include "arduino_ss_display_driver.hpp"
#include "button.hpp"
#include "pin_manager.hpp"
#include <Arduino.h>
#include <avr/io.h>
#include <util/delay.h>

using core::arduino::ArduinoServoMotor;
using core::arduino::ArduinoSevenSegmentsDisplayDriver;
using core::arduino::Button;
using core::arduino::PinManager;
using core::display::DisplayDigit;
using core::display::DisplayDigitHelper;
using core::display::DisplayDriver;

int main()
{
  const auto arduino_display_driver = ArduinoSevenSegmentsDisplayDriver(
      ArduinoSevenSegmentsDisplayDriver::Pins{
          .segment_a = PD0,
          .segment_b = PD1,
          .segment_c = PD2,
          .segment_d = PD3,
          .segment_e = PD4,
          .segment_f = PD5,
          .segment_g = PD6,
          .digit_1 = PC5, // o dígito mais à direita
          .digit_2 = PC4, // o dígito do meio
          .digit_3 = PC3, // o dígito mais à esquerda
      },
      ArduinoSevenSegmentsDisplayDriver::Registers{
          .digits = &PORTC,
          .segments = &PORTD,
      });

  const uint16_t servomotor_step = 50;          // 0,05ms
  const uint16_t servomotor_upper_limit = 2475; // * 2,475ms
  const uint16_t servomotor_lower_limit = 525;  // 0,525ms
  auto servomotor = ArduinoServoMotor(
      &OCR1A, servomotor_step, servomotor_lower_limit, servomotor_upper_limit);

  core::arduino::setup(&servomotor);

  auto decrement_angle_button = Button(PinManager(&PINB, PB3));
  auto increment_angle_button = Button(PinManager(&PINB, PB4));

  uint8_t digit = 0;

  while (true)
  {
    if (!core::arduino::can_read_buttons()) continue;

    increment_angle_button.check();
    decrement_angle_button.check();

    if (increment_angle_button.has_changed() &&
        increment_angle_button.has_been_pressed())
    {
      servomotor.increment_angle();
      digit++;
      digit %= 10;
      arduino_display_driver.turn_leds_off();
      arduino_display_driver.set_digit(DisplayDriver::DigitLed::DIG1,
                                       DisplayDigitHelper::from_uint8(digit));
    }

    if (decrement_angle_button.has_changed() &&
        decrement_angle_button.has_been_pressed())
    {
      servomotor.decrement_angle();
      digit = digit == 0 ? 9 : digit - 1;
      arduino_display_driver.turn_leds_off();
      arduino_display_driver.set_digit(DisplayDriver::DigitLed::DIG1,
                                       DisplayDigitHelper::from_uint8(digit));
    }

    core::arduino::read_button();
  }

  return 0;
}

// ISR(TIMER1_COMPA_vect) {
//   PORTB ^= 1;
// }
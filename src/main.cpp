#include "arduino_servormotor.hpp"
#include "arduino_setup.hpp"
#include "arduino_ss_display_driver.hpp"
#include "button.hpp"
#include "pin_manager.hpp"
#include <Arduino.h>

using core::arduino::ArduinoServoMotor;
using core::arduino::ArduinoSevenSegmentsDisplayDriver;
using core::arduino::Button;
using core::arduino::PinManager;
using core::display::DisplayDigit;
using core::display::DisplayDigitHelper;
using core::display::DisplayDriver;

const auto arduino_display_driver =
    ArduinoSevenSegmentsDisplayDriver(ArduinoSevenSegmentsDisplayDriver::Pins{
        .segment_a = PinManager(&PORTD, PD0),
        .segment_b = PinManager(&PORTD, PD1),
        .segment_c = PinManager(&PORTD, PD2),
        .segment_d = PinManager(&PORTD, PD3),
        .segment_e = PinManager(&PORTD, PD4),
        .segment_f = PinManager(&PORTD, PD5),
        .segment_g = PinManager(&PORTD, PD6),
        .digit_1 = PinManager(&PORTC, PC5), // o dígito mais à direita
        .digit_2 = PinManager(&PORTC, PC4), // o dígito do meio
        .digit_3 = PinManager(&PORTC, PC3), // o dígito mais à esquerda
    });

const uint16_t servomotor_step = 50;          // 0,05ms
const uint16_t servomotor_upper_limit = 2475; // * 2,475ms
const uint16_t servomotor_lower_limit = 525;  // 0,525ms
auto servomotor = ArduinoServoMotor(
    &OCR1A, servomotor_step, servomotor_lower_limit, servomotor_upper_limit);

int main()
{
  core::arduino::setup(&servomotor);

  auto decrement_angle_button = Button(PinManager(&PINB, PB3));
  auto increment_angle_button = Button(PinManager(&PINB, PB4));

  while (true)
  {
    if (!core::arduino::can_read_buttons()) continue;

    increment_angle_button.check();
    decrement_angle_button.check();

    if (increment_angle_button.has_changed() &&
        increment_angle_button.has_been_pressed())
    {
      servomotor.increment_angle();
    }

    if (decrement_angle_button.has_changed() &&
        decrement_angle_button.has_been_pressed())
    {
      servomotor.decrement_angle();
    }

    core::arduino::read_button();
  }

  return 0;
}

// Não há vantagem alguma em utilizar o valor OCR1A como métrica para realizar o
// chaveamento, uma vez que ele é dinâmico (e, logo, instável neste contexto).
// Por isso, multiplexamos os leds a cada 20ms — que é o intervalo em que essa
// interrupção é acionada.
ISR(TIMER1_OVF_vect)
{
  static uint8_t active_digit = 0;
  const auto angle = servomotor.to_angle();

  DisplayDriver::DigitLed digit_led;
  DisplayDigit angle_digit;

  switch (active_digit)
  {
  case 0:
    digit_led = DisplayDriver::DIG1;
    angle_digit = DisplayDigitHelper::from_uint8(angle / 100);
    break;
  case 1:
    digit_led = DisplayDriver::DIG2;
    angle_digit = DisplayDigitHelper::from_uint8((angle / 10) % 10);
    break;
  default:
    digit_led = DisplayDriver::DIG3;
    angle_digit = DisplayDigitHelper::from_uint8(angle % 10);
    break;
  }

  arduino_display_driver.turn_leds_off();
  arduino_display_driver.set_digit(digit_led, angle_digit);

  active_digit++;
  active_digit %= 3;
}